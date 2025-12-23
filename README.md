# C语言用户数据库系统（Calculate 项目）

一个用纯 C 语言实现的简易用户管理系统，支持从文件（users.txt）加载/保存数据。

## 功能
- 添加用户
- 删除用户
- 修改用户
- 查询/列表显示用户
- 数据持久化（读写 users.txt）

## 文件说明
- `main.c`：主程序、菜单逻辑
- `database.c` / `database.h`：核心数据库操作（load_from_file、save_to_file 等）
- `Stack.c`、`postfix.c` 等：辅助模块（栈、后缀表达式计算等）
- `calculate.sln`：Visual Studio 解决方案文件

## 如何运行
1. 用 Visual Studio 打开 `calculate.sln`
2. 生成解决方案（Ctrl + Shift + B）
3. 运行（F5）
4. 数据文件 `users.txt` 会自动在 exe 同目录创建/读取

## 示例数据格式（users.txt）
