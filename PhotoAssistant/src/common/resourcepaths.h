#ifndef RESOURCEPATHS_H
#define RESOURCEPATHS_H

#include <QString>
#include <QStringList>

// =============================================================================
// resourcepaths.h —— 资源根目录与安全路径解析（E 维护，全员只读调用）
// -----------------------------------------------------------------------------
// 【规避红线：全工程禁止在代码里写死任何开发机绝对路径（Linux 家目录或 Windows 盘符均不可）。】
//
// 解析优先级（由 initialize() 在 main() 启动时确定一次）：
//   1) 命令行参数  --assets-dir <目录>
//   2) 环境变量    PHOTOASSISTANT_ASSETS
//   3) 程序目录    可执行文件所在目录/assets（默认）
// 板端部署只要把 assets 放在二进制同级目录即可，无需改一行代码。
//
// 使用方式：
//   ResourcePaths::initialize(app.arguments());   // main.cpp 中调用一次
//   QString p = ResourcePaths::assetFilePath("photos/photo01.jpg"); // 得到可读绝对路径
//   QString q = ResourcePaths::qrc("photos/photo01.jpg");           // 得到 "qrc:/photos/..." 形式
// 若文件不存在，会返回空串并可经 lastError() 取原因，调用方据此弹窗提示，禁止闪退。
// =============================================================================

class ResourcePaths
{
public:
    // 在 QApplication 创建后调用一次；解析并缓存资源根目录
    static void initialize(const QStringList &appArguments);

    // 资源根目录的绝对路径（末尾不含分隔符）
    static QString assetsRoot();

    // 把相对 key 拼到资源根目录，返回绝对路径；文件不存在返回空串
    static QString assetFilePath(const QString &relativeKey);

    // 相对 key 对应的 qrc 资源 URL（用于打包进二进制的资源）
    static QString qrc(const QString &relativeKey);

    // 最近一次 assetFilePath 失败的原因（空串表示无错误）
    static QString lastError();

private:
    ResourcePaths() = delete;   // 纯静态工具类，禁止实例化
};

#endif // RESOURCEPATHS_H
