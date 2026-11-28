#include <stdio.h>

int add(int a, int b)
{
    return a + b;
}


/* 被测函数：验证函数、循环与基本运算是否正常 */
int sum(int n)
{
    int total = 0;
    int i;
    for (i = 1; i <= n; ++i) {
        total += i;
    }
    return total;
}

struct Point {
    int x;
    int y;
};

int main(void)
{
    printf("Hello, VS Code + MinGW-w64 GCC!\n");
    printf("3 + 5 = %d\n", add(3, 5));


        struct Point p;

    printf("=== C 语言环境测试 ===\n\n");

    /* 1. 编译器信息 */
    printf("[1] 编译器信息\n");
#ifdef __GNUC__
    printf("    编译器: GCC %d.%d.%d\n", __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__);
#else
    printf("    编译器: 非 GCC\n");
#endif
#ifdef __STDC_VERSION__
    printf("    C 标准版本: %ld\n", (long)__STDC_VERSION__);
#else
    printf("    C 标准: C89/C90（无 __STDC_VERSION__）\n");
#endif
    printf("    指针大小: %d 字节\n\n", (int)sizeof(void *));

    /* 2. 基本输出 */
    printf("[2] 输出测试: Hello, C!\n\n");

    /* 3. 函数与循环 */
    printf("[3] 计算 1+2+...+10 = %d\n\n", sum(10));

    /* 4. 结构体 */
    p.x = 3;
    p.y = 4;
    printf("[4] 结构体测试: 点(%d, %d)\n\n", p.x, p.y);

    printf("=== 所有测试完成 ===\n");

    
    return 0;
}
