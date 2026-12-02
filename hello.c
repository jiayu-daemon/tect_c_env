#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int read_finite_number(const char *prompt, double *value)
{
    char input[256];
    char *end;
    double parsed;
    size_t length;

    printf("%s", prompt);
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "输入错误：未能读取数值。\n");
        return 0;
    }

    length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    } else if (length == sizeof(input) - 1 && !feof(stdin)) {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        fprintf(stderr, "输入错误：数值输入过长。\n");
        return 0;
    }

    errno = 0;
    parsed = strtod(input, &end);
    if (end == input || errno == ERANGE || !isfinite(parsed)) {
        fprintf(stderr, "输入错误：请输入有效的有限数值。\n");
        return 0;
    }

    while (isspace((unsigned char)*end)) {
        ++end;
    }
    if (*end != '\0') {
        fprintf(stderr, "输入错误：数值后不能包含其他字符。\n");
        return 0;
    }

    *value = parsed;
    return 1;
}

int main(void)
{
    double feature;
    double threshold;

    if (!read_finite_number("请输入数值特征：", &feature) ||
        !read_finite_number("请输入分类阈值：", &threshold)) {
        return EXIT_FAILURE;
    }

    if (feature < threshold) {
        printf("分类结果：低类（特征值 %.17g < 阈值 %.17g）\n",
               feature, threshold);
    } else {
        printf("分类结果：高类（特征值 %.17g >= 阈值 %.17g）\n",
               feature, threshold);
    }

    return EXIT_SUCCESS;
}
