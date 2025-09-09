#include "db.h"
#include <muduo/base/Logging.h>

using namespace muduo;

static string server = "127.0.0.1";
static string user = "root";
static string password = "123456";
static string dbname = "Chat";

// 初始化数据库连接
MySQL::MySQL()
{
    _conn = mysql_init(nullptr);
}
// 释放数据库连接资源
MySQL::~MySQL()
{
    if (_conn != nullptr)
        mysql_close(_conn);
}
// 连接数据库
bool MySQL::connect()
{
    MYSQL *p = mysql_real_connect(_conn, server.c_str(), user.c_str(), password.c_str(), dbname.c_str(), 3306, nullptr, 0);
    if (p != nullptr)
    {
        mysql_query(_conn, "set names utf8mb4");
        // LOG_INFO("connect mysql success!");
        LOG_INFO << "connect mysql success!";
    }
    else
    {
        // LOG_ERROR("MySQL connection failed: %s (Error code: %d)",
        //           mysql_error(_conn),
        //           mysql_errno(_conn));
        LOG_ERROR << "MySQL connection failed: " << mysql_error(_conn) << " (Error code: " << mysql_errno(_conn) << ")";
    }
    return p;
}
// 更新操作
bool MySQL::update(string sql)
{
    if (mysql_query(_conn, sql.c_str()))
    {
        // LOG_INFO("%s:%d:%s更新失败!", , __LINE__, sql.c_str());
        LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql.c_str() << "更新失败!";
        return false;
    }
    return true;
}
// 查询操作
MYSQL_RES *MySQL::query(string sql)
{
    if (mysql_query(_conn, sql.c_str()))
    {
        // LOG_INFO("%s:%d:%s查询失败!", __FILE__, __LINE__, sql.c_str());
        LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql.c_str() << "查询失败!";
        return nullptr;
    }
    return mysql_use_result(_conn);
}

// 获取连接
MYSQL *MySQL::getConnection()
{
    return _conn;
}