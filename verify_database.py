"""数据库结构与基本数据操作验证。仅依赖 Python 标准库。"""
from pathlib import Path
import hashlib
import sqlite3
import tempfile

ROOT = Path(__file__).resolve().parent
SCHEMA = ROOT / "database_schema.sql"


def main():
    with tempfile.TemporaryDirectory() as tmp:
        db_path = Path(tmp) / "clinic_test.db"
        conn = sqlite3.connect(db_path)
        conn.execute("PRAGMA foreign_keys = ON")
        conn.executescript(SCHEMA.read_text(encoding="utf-8"))

        # 1. 默认账号密码摘要验证
        saved_hash = conn.execute(
            "SELECT PASSWORD FROM User WHERE USERNAME = ?", ("admin",)
        ).fetchone()[0]
        assert saved_hash == hashlib.sha256(b"123456").hexdigest()
        print("[PASS] 默认账号密码摘要验证")

        # 2. 查询无结果
        rows = conn.execute(
            "SELECT * FROM Patient WHERE NAME LIKE ?", ("%不存在的患者%",)
        ).fetchall()
        assert rows == []
        print("[PASS] 无匹配查询返回 0 条记录")

        # 3. 身份证号唯一约束
        try:
            conn.execute(
                "INSERT INTO Patient(ID, ID_CARD, NAME, SEX, DOB, AGE, CREATEDTIMESTAMP) "
                "VALUES(?, ?, ?, ?, ?, ?, ?)",
                ("P_DUP", "TEST000000000001", "重复身份证测试", 0, "2000-01-01", 26, "2026-11-30")
            )
            raise AssertionError("重复身份证号未被拒绝")
        except sqlite3.IntegrityError:
            print("[PASS] 重复身份证号被 UNIQUE 约束拒绝")

        # 4. 必填字段约束
        try:
            conn.execute(
                "INSERT INTO Patient(ID, ID_CARD, NAME, SEX, DOB, AGE, CREATEDTIMESTAMP) "
                "VALUES(?, ?, ?, ?, ?, ?, ?)",
                ("P_NULL", "TEST000000000099", None, 0, "2000-01-01", 26, "2026-11-30")
            )
            raise AssertionError("空姓名未被拒绝")
        except sqlite3.IntegrityError:
            print("[PASS] 空姓名被 NOT NULL 约束拒绝")

        # 5. 更新后重新查询
        conn.execute("UPDATE Patient SET NAME = ? WHERE ID = ?", ("张三（已修改）", "P0001"))
        updated = conn.execute("SELECT NAME FROM Patient WHERE ID = ?", ("P0001",)).fetchone()[0]
        assert updated == "张三（已修改）"
        print("[PASS] 修改后重新查询得到更新值")

        # 6. 删除后重新查询
        conn.execute("DELETE FROM Patient WHERE ID = ?", ("P0003",))
        deleted = conn.execute("SELECT COUNT(*) FROM Patient WHERE ID = ?", ("P0003",)).fetchone()[0]
        assert deleted == 0
        print("[PASS] 删除后记录不存在")

        # 7. 外键约束
        try:
            conn.execute(
                "INSERT INTO History(ID, USER_ID, EVENT, TIMESTAMP) VALUES(?, ?, ?, ?)",
                ("H_BAD", "NO_SUCH_USER", "测试外键", "2026-11-30")
            )
            raise AssertionError("无效外键未被拒绝")
        except sqlite3.IntegrityError:
            print("[PASS] History 无效 USER_ID 被外键约束拒绝")

        conn.commit()
        conn.close()
        print("全部数据库脚本验证通过。此结果不等同于 Qt GUI 已完成编译和运行测试。")


if __name__ == "__main__":
    main()
