#ifndef DATABASE_H
#define DATABASE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define MAX_NAME 50
#define MAX_USERS 100

typedef struct {
	int id;
	char name[MAX_NAME];
	int age;
} User;

extern User users[MAX_USERS];
extern int user_count;

void add_users();
void list_users();
void delete_users();
void search_users();
void modify_users();
void save_to_file();
void load_from_file();


#endif
