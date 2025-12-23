#include "database.h"
#include <stdio.h>



//保存文件
void save_to_file() {
	FILE* fp = fopen("D:\\2025_CODE\\calculate\\users.txt", "w");
	if (fp == NULL) {
		printf("错误：无法打开文件保存数据！\n");
		return;
	}

	fprintf(fp, "%d\n", user_count);

	for (int i = 0; i < user_count; i++) {
		fprintf(fp, "%-8d%-8s%-8d\n", users[i].id, users[i].name, users[i].age);
	}

	fclose(fp);
	printf("数据已成功保存到 users.txt!\n");
}

void load_from_file() {
	FILE* fp = fopen("D:\\2025_CODE\\calculate\\users.txt", "r");
	if (fp == NULL) {

		printf("无保存的数据文件，将从空数据开始。\n");
		user_count = 0;
		return;
	}

	int result = fscanf(fp, "%d", &user_count);

	if (result != 1)
	{
		printf("文件读取失败！\n");
		fclose(fp);
		user_count = 0;
		return;

	}

	if (user_count < 0 || user_count > MAX_USERS)
	{
		printf("用户数量无效！\n");
		fclose(fp);
		user_count = 0;
		return;
	}

	for (int i = 0; i < user_count; i++) {
		//假设name长度为NAME_LEN

		int r1 = fscanf(fp, "%d", &users[i].id);
		int r2 = fscanf(fp, "%s", users[i].name);
		int r3 = fscanf(fp, "%d", &users[i].age);

		if (r1 != 1 || r2 != 1 || r3 != 1) {
			printf("第 %d 条数据读取错误，停止加载！\n", i + 1);
			user_count = i;
			break;

		}

	}
	fclose(fp);
	printf("成功读取%d个用户数据\n", user_count);
}