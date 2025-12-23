#include "database.h"
#include <stdio.h>


User users[MAX_USERS];
int user_count = 0;

void add_users() {
	char buffer[100];
	if (user_count >= MAX_USERS) {
		printf("数据库已满！\n");
		return;
	}
	User* u = &users[user_count];


	int new_id;
	int id_exists;

	do {
		id_exists = 0;
		printf("输入ID：");
		fgets(buffer, sizeof(buffer), stdin);
		sscanf(buffer, "%d", &new_id);

		for (int i = 0; i < user_count; i++) {
			if (users[i].id == new_id) {
				printf("ID%d已存在，请重新输入！\n", new_id);
				id_exists = 1;
				break;
			}
		}
	} while (id_exists);

	u->id = new_id;

	printf("输入姓名：");
	fgets(u->name, MAX_NAME, stdin);

	size_t len = strlen(u->name);
	if (len > 0 && u->name[len - 1] == '\n') {
		u->name[len - 1] = '\0';
	}

	printf("输入年龄：");
	fgets(buffer, sizeof(buffer), stdin);
	sscanf(buffer, "%d", &u->age);

	user_count++;
	printf("添加成功！当前总数：%d\n", user_count);
}

void list_users() {
	if (user_count == 0) {
		printf("数据库为空！\n");
		return;
	}
	printf("\n===当前所有用户===\n");
	printf("ID\t姓名\t年龄\n");
	printf("---------------------\n");
	for (int i = 0; i < user_count; i++) {
		printf("%d\t%s\t%d\n", users[i].id, users[i].name, users[i].age);
	}
}
//按ID删除用户

void delete_users() {
	int id;
	char input[10];

	printf("输入要删除的用户 ID：");
	fgets(input, sizeof(input), stdin);
	id = atoi(input);

	int found = -1;
	for (int i = 0; i < user_count; i++) {
		if (users[i].id == id) {
			found = i;
			break;
		}
	}

	if (found == -1) {
		printf("未找到ID为%d的用户！\n", id);
		return;
	}
	for (int i = found; i < user_count - 1; i++) {
		users[i] = users[i + 1];
	}
	user_count--;
	printf("用户已删除！\n");

}
//查找用户信息

void search_users() {

	char search_name[MAX_NAME];
	printf("输入要查找的名字（支持部分匹配）：");

	fgets(search_name, MAX_NAME, stdin);
	search_name[strcspn(search_name, "\n")] = '\0';

	int found = 0;
	printf("===查找结果===\n");
	for (int i = 0; i < user_count; i++) {
		if (strstr(users[i].name, search_name) != NULL) {
			printf("%d\t%-15s\t%d\n", users[i].id, users[i].name, users[i].age);
			found = 1;
		}
	}
	if (!found) {
		printf("未找到包含\"%s\"的用户\n!", search_name);
	}

}
//修改用户信息

void modify_users() {
	int id;
	char input[20];
	char buffer[100];

	if (user_count == 0) {
		printf("数据库为空，无法修改！\n");
		return;
	}

	printf("输入要修改的用户ID：");
	fgets(input, sizeof(input), stdin);
	id = atoi(input);

	int found = -1;
	for (int i = 0; i < user_count; i++) {
		if (users[i].id == id) {
			found = i;
			break;
		}
	}
	if (found == -1) {
		printf("未找到该用户！\n");
		return;
	}

	printf("\n当前用户信息：\n");
	printf("ID：%d,姓名:%s,年龄：%d\n",
		users[found].id, users[found].name, users[found].age);
	int choice;
	do {
		printf("\n选择要修改的内容:\n");
		printf("1.修改ID\n");
		printf("2.修改姓名\n");
		printf("3.修改年龄\n");
		printf("4.完成修改并返回\n");
		printf("请选择:");

		fgets(input, sizeof(input), stdin);
		choice = atoi(input);


		switch (choice) {
		case 1: {
			int new_id;

			printf("请输入新的ID:");
			fgets(buffer, sizeof(buffer), stdin);
			new_id = atoi(buffer);

			int id_exist = 0;
			for (int i = 0; i < user_count; i++)
			{
				if (i != found && users[i].id == new_id) {
					id_exist = 1;
					break;
				}

			}

			if (id_exist) {

				printf("ID %d 已存在！\n", new_id);
			}
			else {
				users[found].id = new_id;
				printf("用户 %s 的ID已修改为 %d ", users[found].name, new_id);
			}
			break;
		}
		case 2: {

			printf("请输入新的姓名：\n");
			fgets(users[found].name, MAX_NAME, stdin);
			size_t len = strlen(users[found].name);
			if (len > 0 && users[found].name[len - 1] == '\n') {
				users[found].name[len - 1] = '\0';
			}

			printf("原用户的姓名已修改为：%s\n", users[found].name);
			break;
		}
		case 3: {

			int new_age;
			printf("请输入新的年龄:\n");
			fgets(buffer, sizeof(buffer), stdin);

			new_age = atoi(buffer);
			users[found].age = new_age;

			printf("用户 %s 的年龄已修改为:%d", users[found].name, new_age);
			break;

		}
		case 4:
			printf("修改完成!\n");
			break;
		default:
			printf("无效选择！\n");
			break;
		}
	} while (choice != 4);
}

