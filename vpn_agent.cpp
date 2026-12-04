#include <charconv>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>

namespace {

struct Endpoint {
    std::string address;
    unsigned int port;
};

bool parse_decimal(std::string_view text, unsigned int &value)
{
    if (text.empty()) {
        return false;
    }

    const auto result =
        std::from_chars(text.data(), text.data() + text.size(), value);
    return result.ec == std::errc{} && result.ptr == text.data() + text.size();
}

bool is_ipv4_address(std::string_view address)
{
    std::size_t start = 0;
    unsigned int octets = 0;

    while (start <= address.size()) {
        const std::size_t end = address.find('.', start);
        const std::size_t length =
            end == std::string_view::npos ? address.size() - start : end - start;
        unsigned int octet = 0;

        if (!parse_decimal(address.substr(start, length), octet) || octet > 255) {
            return false;
        }

        ++octets;
        if (end == std::string_view::npos) {
            break;
        }
        start = end + 1;
    }

    return octets == 4;
}

std::optional<Endpoint> parse_endpoint(std::string_view input)
{
    const std::size_t separator = input.find(':');
    if (separator == std::string_view::npos ||
        input.find(':', separator + 1) != std::string_view::npos) {
        return std::nullopt;
    }

    const std::string_view address = input.substr(0, separator);
    const std::string_view port_text = input.substr(separator + 1);
    unsigned int port = 0;

    if (!is_ipv4_address(address) || !parse_decimal(port_text, port) ||
        port == 0 || port > 65535) {
        return std::nullopt;
    }

    return Endpoint{std::string(address), port};
}

void print_help()
{
    std::cout << "Commands:\n"
              << "  connect <IPv4>:<port>  Simulate connecting to a VPN endpoint\n"
              << "  disconnect             Simulate disconnecting\n"
              << "  status                 Show the agent state\n"
              << "  help                   Show this help\n"
              << "  exit                   Quit the agent\n"
              << "\nThis prototype does not create an encrypted tunnel.\n";
}

bool has_no_extra_arguments(std::istringstream &arguments)
{
    std::string extra;
    return !(arguments >> extra);
}

} // namespace

int main()
{
    std::optional<Endpoint> active_endpoint;
    std::string line;

    std::cout << "VPN agent prototype. Type 'help' for commands.\n";
    while (std::cout << "vpn> " && std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        std::string argument;

        if (!(input >> command)) {
            continue;
        }

        if (command == "help") {
            if (!has_no_extra_arguments(input)) {
                std::cout << "Usage: help\n";
            } else {
                print_help();
            }
        } else if (command == "connect") {
            if (!(input >> argument) || !has_no_extra_arguments(input)) {
                std::cout << "Usage: connect <IPv4>:<port>\n";
                continue;
            }
            if (active_endpoint) {
                std::cout << "Already connected; disconnect before connecting again.\n";
                continue;
            }

            const auto endpoint = parse_endpoint(argument);
            if (!endpoint) {
                std::cout << "Invalid endpoint. Use IPv4:port (port 1-65535).\n";
                continue;
            }

            active_endpoint = endpoint;
            std::cout << "Simulated connection established to "
                      << active_endpoint->address << ':' << active_endpoint->port
                      << ".\n";
        } else if (command == "disconnect") {
            if (!has_no_extra_arguments(input)) {
                std::cout << "Usage: disconnect\n";
            } else if (!active_endpoint) {
                std::cout << "Not connected.\n";
            } else {
                active_endpoint.reset();
                std::cout << "Simulated connection closed.\n";
            }
        } else if (command == "status") {
            if (!has_no_extra_arguments(input)) {
                std::cout << "Usage: status\n";
            } else if (active_endpoint) {
                std::cout << "State: simulated connected to "
                          << active_endpoint->address << ':' << active_endpoint->port
                          << '\n';
            } else {
                std::cout << "State: disconnected\n";
            }
        } else if (command == "exit" || command == "quit") {
            if (!has_no_extra_arguments(input)) {
                std::cout << "Usage: exit\n";
                continue;
            }
            break;
        } else {
            std::cout << "Unknown command. Type 'help' for commands.\n";
        }
    }

    return std::cin.bad() ? 1 : 0;
}
