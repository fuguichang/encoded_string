#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

char* decodeString(const char *s) {
    static char result[MAX_LEN]; // 解码后的结果
    int index = 0; // 当前填充的位置
    int cur_num = 0;
    char cur_str[MAX_LEN];  // 当前正在构造的字符串
    int cur_str_len = 0;    // 当前字符串的长度

    for (int i = 0; s[i] != '\0'; i++) {
        char ch = s[i];

        if (isdigit(ch)) {
            cur_num = cur_num * 10 + (ch - '0');
        } else if (ch == '[') {
            // 如果遇到 '[', 就记录当前字符串并重置
            cur_str[cur_str_len] = '\0';  
            index = cur_str_len = 0;     
        } else if (ch == ']') {
            // 遇到 ']', 重复当前字符串并拼接到结果中
            for (int j = 0; j < cur_num; j++) {
                for (int k = 0; k < cur_str_len; k++) {
                    result[index++] = cur_str[k];
                }
            }
            cur_num = 0; 
        } else {
            // 普通字母直接添加到当前字符串
            cur_str[cur_str_len++] = ch;
        }
    }

    result[index] = '\0'; 
    return result;
}

int main() {
    printf("%s\n", decodeString("3[a]2[bc]"));      // aaabcbc
    printf("%s\n", decodeString("3[a2[c]]"));       // accaccacc
    printf("%s\n", decodeString("2[abc]3[cd]ef"));  // abcabccdcdcdef
    return 0;
}
