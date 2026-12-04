# C 数值阈值二分类器

程序依次读取一个数值特征和一个分类阈值，并输出分类结果：

- 特征值小于阈值时归入“低类”。
- 特征值大于或等于阈值时归入“高类”，因此等于阈值归入高类。
- 输入必须是有限数值；空输入、非数值、数值范围溢出或数值后带有其他字符都会报错并以非零状态退出。

使用 GCC 编译并运行：

```sh
gcc -std=c99 -Wall -Wextra -pedantic hello.c -o classifier
./classifier
```

Windows 命令提示符下可运行 `classifier.exe`。按提示分别输入特征值和阈值，例如输入 `5` 和 `5`，结果为“高类”。

## VPN agent prototype

`vpn_agent.cpp` is a C++17 command-line prototype for managing a simulated VPN
connection. It accepts IPv4 endpoints in `IP:port` form and supports `connect`,
`disconnect`, `status`, `help`, and `exit`.

This is only a state-management demo: it does not open a network connection,
configure a Windows tunnel, or provide VPN encryption. Build it from the
VS Code task **build vpn_agent.cpp**, then run `vpn_agent.exe`.
