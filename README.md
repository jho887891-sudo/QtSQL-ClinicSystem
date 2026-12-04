# QtSQL 医院诊疗系统（实验三）

## 1. 项目功能

- 用户登录验证：默认账号 `admin`，默认密码 `123456`。
- 患者信息列表：使用 `QSqlTableModel + QSortFilterProxyModel + QTableView` 显示与筛选。
- 患者信息新增、修改、删除：通过预处理 `QSqlQuery` 执行 SQL；删除前二次确认。
- 表格内编辑：性别列使用自定义 `SexDelegate` 下拉编辑；点击“保存表格修改”后提交到数据库。
- 界面切换：使用 `QStackedWidget` 管理登录页、首页和患者管理页。
- 数据完整性：姓名和身份证号必填；身份证号唯一；性别和年龄有 CHECK 约束；数据库异常会显示提示。
- 操作记录：登录、新增、修改、删除等操作写入 `History` 表。
- 医生、科室表：已建立数据库结构，属于选做扩展；本版本未制作独立管理界面。

## 2. 开发环境

- Qt 6.7.3
- C++17
- CMake
- Qt Widgets、Qt SQL
- SQLite（Qt 的 QSQLITE 驱动）

## 3. 使用 Qt Creator 运行（推荐）

1. 安装 Qt 6.7.3，并在安装组件中勾选对应编译器、Qt Widgets、Qt SQL 和 Qt Creator。
2. 解压项目文件夹。
3. 打开 Qt Creator，选择“文件 → 打开文件或项目”，选择项目根目录中的 `CMakeLists.txt`。
4. 选择 Qt 6.7.3 对应的 Desktop Kit，等待 CMake 配置完成。
5. 点击左下角运行按钮（绿色三角形）启动程序。
6. 首次运行会自动创建 SQLite 数据库、数据表和三条演示患者记录。
7. 使用 `admin / 123456` 登录。

如果启动时提示 `QSQLITE driver not loaded`，检查 Qt 安装目录下是否存在 `sqldrivers/qsqlite.dll`（Windows）或对应平台的 QSQLITE 插件，并确保运行时插件路径正确。

## 4. 数据库文件位置

程序默认将数据库保存在 Qt 的应用数据目录中，登录界面底部状态栏会显示完整数据库路径。可以在 Navicat 中选择 SQLite 连接并打开该 `clinic.db` 文件，检查 Patient、User、History、Doctor、Department 五张表。

如果希望指定数据库文件位置，可在 Qt Creator 的“项目 → 运行 → 环境”中添加环境变量：

- 变量名：`CLINIC_DB_PATH`
- 变量值：你希望使用的数据库完整路径，例如 `D:/QtClinicData/clinic.db`

程序会在指定位置创建数据库和表。

`database_schema.sql` 可单独在 Navicat 的 SQLite 查询窗口执行，用于查看或初始化数据库结构。若已由程序自动创建数据库，不需要重复执行。

## 5. 数据库字段

### Patient

| 字段 | 类型 | 说明 |
|---|---|---|
| ID | TEXT | 主键，程序生成 |
| ID_CARD | TEXT | 身份证号，非空且唯一 |
| NAME | TEXT | 患者姓名，非空 |
| SEX | INTEGER | 0=男，1=女 |
| DOB | TEXT | 出生日期，ISO 日期格式 |
| HEIGHT | REAL | 身高，cm |
| WEIGHT | REAL | 体重，kg |
| MOBILEPHONE | TEXT | 联系电话 |
| AGE | INTEGER | 根据出生日期计算 |
| CREATEDTIMESTAMP | TEXT | 创建时间 |

### 其他数据表

- `User(ID, FULLNAME, USERNAME, PASSWORD)`：用户信息，密码保存 SHA-256 摘要。
- `History(ID, USER_ID, EVENT, TIMESTAMP)`：用户操作记录，`USER_ID` 外键关联 User。
- `Department(ID, NAME)`：科室信息。
- `Doctor(ID, EMPLOYEE_NO, NAME, DEPARTMENT_ID)`：医生信息，科室字段关联 Department。

## 6. 代码结构

- `main.cpp`：应用入口、数据库初始化失败提示。
- `databasemanager.*`：SQLite 连接、建表、初始数据、登录验证、操作日志。
- `mainwindow.*`：登录页、首页、患者管理页和页面切换。
- `patientdialog.*`：患者新增/修改表单和必填字段校验。
- `sexdelegate.*`：TableView 性别列的自定义编辑代理。
- `database_schema.sql`：数据库建表与演示数据脚本。
- `verify_database.py`：使用 Python 标准库 sqlite3 对 SQL 约束和增删改查进行验证。

## 7. 开发者信息

请在 `mainwindow.cpp` 文件顶部，将 `kDeveloperName` 和 `kStudentId` 修改为自己的真实姓名和学号。实验报告封面也需要填写姓名、学号、班级、实验地点、实验日期和指导老师。

## 8. 建议演示流程

1. 启动程序，先使用错误密码登录，展示错误提示。
2. 使用 `admin / 123456` 登录。
3. 进入患者信息管理，查看三条演示数据。
4. 搜索“张三”，再输入不存在的关键词，展示无结果状态。
5. 新增一条患者记录；尝试不填写姓名或身份证号，展示必填校验。
6. 修改患者信息并保存；可在 Navicat 中查看 Patient 表验证数据变化。
7. 删除一条患者记录，先点击“否”取消，再次操作点击“是”确认删除。
8. 双击表格性别列，修改后点击“保存表格修改”。
9. 展示 History 表和 Git 提交历史。

## 9. 重要说明

当前交付包含完整 Qt/C++ 项目源码和 SQL 数据库脚本。本次运行环境没有安装 Qt 6.7.3，因此未在此环境实际编译 Qt GUI；请在本机 Qt Creator 中配置 Qt 6.7.3 后运行，并按实验要求补充真实运行截图和连续操作视频。报告中的数据库脚本验证与 Qt 界面实测应区分记录，不要把未运行的界面写成已经实测通过。
