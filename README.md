# QtSQL-ClinicSystem

基于 Qt 6、C++17 和 SQLite 的医院患者信息管理系统，用于 QtSQL 数据库模块与 View/Model 结构实验。

## 功能概览

- 用户登录验证与页面切换（QStackedWidget）
- 患者信息列表、筛选、新增、修改和删除
- QSqlTableModel、QSortFilterProxyModel、QTableView
- 自定义性别编辑代理（SexDelegate）
- SQLite 数据库连接、约束和 History 操作记录

## 开发环境

- Qt 6.7.3
- C++17
- CMake 3.21+
- Qt Widgets、Qt SQL、SQLite

## 默认测试账号

- 用户名：`admin`
- 密码：`123456`

## 运行说明

使用 Qt Creator 打开项目中的 `CMakeLists.txt`，选择 Qt 6.7.3 对应的 Desktop Kit，配置并运行。首次启动时程序会初始化 SQLite 数据库和演示数据。

## 验证说明

仓库包含数据库脚本级验证。Qt 图形界面仍需在本机 Qt 6.7.3 环境编译和实际操作验证；数据库脚本测试不等同于 GUI 测试通过。

## 开发者信息

提交作业前，请在 `mainwindow.cpp` 中填写开发者姓名和学号，并按实验要求补充真实运行截图、GitHub 记录及测试视频。
