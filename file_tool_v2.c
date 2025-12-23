#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_FILENAME 256
#define MAX_LINE 1024

int main() {
    char filename[MAX_FILENAME];
    char old_word[50];
    char new_word[50];
    char new_filename[MAX_FILENAME];

    printf("=== C语言单词替换工具 === \n");
    printf("请输入文件名（例如：text.txt）： \n");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';

    printf("输入要替换的单词：");
    fgets(old_word, sizeof(old_word), stdin);
    old_word[strcspn(old_word, "\n")] = '\0';

    printf("输入替换后的单词：");
    fgets(new_word, sizeof(new_word), stdin);
    new_word[strcspn(new_word, "\n")] = '\0';

    // 新文件名
    snprintf(new_filename, sizeof(new_filename), "%s_new.txt", filename);

    FILE* in = fopen(filename, "r");
    if (in == NULL) {
        printf("错误：无法打开文件 %s\n", filename);
        system("pause");
        return 1;
    }

    FILE* out = fopen(new_filename, "w");
    if (out == NULL) {  // 修正：== NULL
        printf("错误：无法创建文件 %s\n", new_filename);
        fclose(in);
        system("pause");
        return 1;
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), in)) {
        char* start = line;  // 当前处理位置指针
        char* pos;

        while ((pos = strstr(start, old_word)) != NULL) {
            // 写入匹配前的部分
            fwrite(start, 1, pos - start, out);
            // 写入新词
            fwrite(new_word, 1, strlen(new_word), out);
            // 移动到匹配后的位置
            start = pos + strlen(old_word);
        }
        // 写入剩余部分（包括换行符）
        fputs(start, out);
    }

    fclose(in);
    fclose(out);

    printf("替换完成！新文件：%s\n", new_filename);
    system("pause");
    return 0;
}