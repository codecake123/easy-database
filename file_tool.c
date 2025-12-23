#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_FILENAME 256

int main() {
	char filename[MAX_FILENAME];
	printf("===C语言文件管理工具 v1:统计单词数 ===\n");
	printf("输入文件名（例如test.txt):");
	fgets(filename, sizeof(filename), stdin);
	filename[strcspn(filename, "\n")] = '\0';

		FILE * fp = fopen(filename, "r");
		if (fp == NULL) {
			printf("错误：无法打开文件 %s\n", filename);
			return 1;//返回0表示程序成功执行 这里返回1
		}

		int word_count = 0;
		int in_word = 0;
		int c;

		while ((c = fgetc(fp)) != EOF) {
			if (isspace(c)) {
				in_word = 0;
			}
			else if (in_word == 0) {
				in_word = 1;
				word_count++;//in_word = 0 且不是空白时才加1
			}
		}
fclose(fp);

printf("文件 %s 中的单词数: %d\n", filename, word_count);
system("pause");
return 0;
}