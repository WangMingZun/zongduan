#include <gtest/gtest.h>
#include "../src/infrastructure/Database.h"

using namespace cs;

TEST(DatabaseTest, Initialization) {
    Database& db = Database::Instance();
    EXPECT_TRUE(db.Initialize("test.db"));
}

TEST(DatabaseTest, Transaction) {
    Database& db = Database::Instance();
    EXPECT_TRUE(db.BeginTransaction());
    EXPECT_TRUE(db.CommitTransaction());
}

TEST(DatabaseTest, InitializationAndCRUD) {
    // Use a dedicated file for this test
    const char* path = "test_cs.db";
    std::remove(path);

    Database& db = Database::Instance();
    EXPECT_TRUE(db.Initialize(path));

    // Create table
    EXPECT_TRUE(db.ExecuteSQL("CREATE TABLE IF NOT EXISTS kv(key TEXT PRIMARY KEY, value TEXT);"));

    // Clean and insert
    EXPECT_TRUE(db.ExecuteSQL("DELETE FROM kv;"));
    EXPECT_TRUE(db.ExecuteSQL("INSERT INTO kv(key,value) VALUES('a','1');"));

    auto rows = db.Query("SELECT key, value FROM kv WHERE key='a';");
    ASSERT_EQ(rows.size(), 1);
    EXPECT_EQ(rows[0].at("key"), "a");
    EXPECT_EQ(rows[0].at("value"), "1");

    db.Close();
    std::remove(path);
}

TEST(DatabaseTest, TransactionRollbackAndCommit) {
    const char* path = "test_cs_tx.db";
    std::remove(path);

    Database& db = Database::Instance();
    EXPECT_TRUE(db.Initialize(path));
    EXPECT_TRUE(db.ExecuteSQL("CREATE TABLE IF NOT EXISTS t(x INTEGER);"));
    EXPECT_TRUE(db.ExecuteSQL("DELETE FROM t;"));

    // Rollback
    EXPECT_TRUE(db.BeginTransaction());
    EXPECT_TRUE(db.ExecuteSQL("INSERT INTO t(x) VALUES(42);"));
    EXPECT_TRUE(db.RollbackTransaction());

    auto rows1 = db.Query("SELECT COUNT(*) AS cnt FROM t;");
    ASSERT_EQ(rows1.size(), 1);
    EXPECT_EQ(rows1[0].at("cnt"), "0");

    // Commit
    EXPECT_TRUE(db.BeginTransaction());
    EXPECT_TRUE(db.ExecuteSQL("INSERT INTO t(x) VALUES(99);"));
    EXPECT_TRUE(db.CommitTransaction());

    auto rows2 = db.Query("SELECT x FROM t WHERE x=99;");
    ASSERT_EQ(rows2.size(), 1);
    EXPECT_EQ(rows2[0].at("x"), "99");

    db.Close();
    std::remove(path);
}
