#include "database.h"
#include <stdio.h>


//主程序
int main(){

	//程序启动时加载数据

	load_from_file();
	int choice;
	char input[10];
	printf("-----简单数据库模拟-----");
	while (1) {
		printf("\n1.添加用户\n2.查看用户\n3.删除用户\n4.寻找用户"
			"\n5.修改用户\n6.保存并退出\n选择;");
		fgets(input, sizeof(input), stdin);
		choice = atoi(input);
		if (choice == 1) add_users();
		else if (choice == 2) list_users();
		else if (choice == 3) delete_users();
		else if (choice == 4) search_users();
		else if (choice == 5) modify_users();
		else if (choice == 6) {
			save_to_file();
			break;
		}
		else printf("无效选择！\n");
		
	}
	printf("再见！\n");
	system("pause");
	return;
}
