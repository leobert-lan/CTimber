#include <QCoreApplication>
#include <timber/Timber.h>
#include <memory>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // 初始化Timber日志系统
    // 添加控制台输出
    timber::Timber::instance().plant(std::make_shared<timber::ConsoleTree>());
    // 添加文件输出
    timber::Timber::instance().plant(std::make_shared<timber::FileTree>("application.log"));

    // 使用日志系统
    timber::Timber::instance().ld("Main", "Application started");
    timber::Timber::instance().li("Main", "Current version: %s", "1.0.0");
    timber::Timber::instance().lw("Main", "This is a warning message");
    timber::Timber::instance().le("Main", "This is an error message");

    // 演示自动推断tag
    timber::Timber::instance().d(TIMBER_TAG, "This message includes file and line number");

    timber::Timber::d("Main", "test");
    timber::Timber::d(TIMBER_TAG, "test2");


    timber::Timber::instance().i("Main", "Application will exit now");

    return 0;
}
