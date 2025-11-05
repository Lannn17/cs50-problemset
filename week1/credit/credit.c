#include <cs50.h>
#include <stdio.h>
#include <string.h> // strlen & strcmp

int main(void)
{
    // 确认输入数字是否为银行卡号
    int sum1 = 0; // 储存提取的单数位置数字和
    int sum2 = 0; // 储存提取的双数位置数字和
    long num;     // 储存输入的银行卡号
    int len;      // 计算输入卡号的位数

    // 计算位数
    num = get_long("Input your credit card number: "); // 赋值语句，输入银行卡号
    long c = num;
    for (len = 1; c / 10 > 0; len++, c = c / 10)
        ;

    // 将卡号转换为字符串
    char num_str[20];             // 创建足够空间的字符串变量
    sprintf(num_str, "%ld", num); // 数字转换为字符串

    // 计算Luhn算法的和
    for (int i = 0; i < len; i++) // 提取每一位数字
    {
        int digit = num_str[len - 1 - i] - '0'; // 字符转为数字
        if (i % 2 != 0)
        {
            if (digit * 2 >= 10)
            {
                sum1 = sum1 + (digit * 2 - 9);
            }
            else
            {
                sum1 = sum1 + digit * 2;
            }
        }
        else
        {
            sum2 = sum2 + digit;
        }
    }

    // 测试银行卡有效性
    if (len == 13 || len == 15 || len == 16)
    {
        if ((sum1 + sum2) % 10 == 0)
        {
            char firsttwo[3] = {num_str[0], num_str[1], '\0'}; // 取前两位
            int t1 = (firsttwo[0] - '0') * 10 + (firsttwo[1] - '0');
            int t2 = num_str[0] - '0'; // 取第一位
            if ((t1 == 34 || t1 == 37) && len == 15)
            {
                printf("AMEX\n");
            }
            else if ((t1 == 51 || t1 == 52 || t1 == 53 || t1 == 54 || t1 == 55) && len == 16)
            {
                printf("MASTERCARD\n");
            }
            else if (t2 == 4 && (len == 13 || len == 16))
            {
                printf("VISA\n");
            }
            else
            {
                printf("INVALID\n");
            }
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }
}
