#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unistd.h>
#include <map>
#include <cstdlib>
using namespace std;

// ANSI 颜色定义
const std::string RESET  = "\033[0m";
const std::string RED    = "\033[31m";
const std::string GREEN  = "\033[32m";
const std::string YELLOW = "\033[33m";
const std::string CYAN   = "\033[36m";
const std::string PURPLE = "\033[35m";

void moo() {
    cout <<"                  (__)" << endl;
    cout <<"                  (oo)" << endl;
    cout <<"            /------\\/" << endl;
    cout <<"           / |     ||" << endl;
    cout <<"          *  /\\---/\\" << endl;
    cout <<"             ~~   ~~" << endl;
    cout << R"(..."Have you mooed today?"...)" << std::endl;
}
void moomoo() {
    cout<<"                     ("<<YELLOW<<"__"<<RESET<<")"<<endl;
    cout<<RED<<"             -------"<<YELLOW<<"~("<<CYAN<<".."<<YELLOW<<")~"<<endl;
    cout<<YELLOW<<"               ,----"<<RED<<"\\"<<YELLOW<<"("<<PURPLE<<"oo"<<YELLOW<<")"<<endl;
    cout<<YELLOW<<"              /|____|,'"<<endl;
    cout<<YELLOW<<"               /\\   /\\"<<endl;
    cout<<GREEN<<"wWwWwWwWwWwWwWwWwWwWwWwWwWwWw"<<endl;
    cout<<"...\"Have you mooed today?\"..."<<endl;
}
void moomoomoo() {
    cout<<"                       \\ /"<<endl;
    cout<<"    mOOh  (__)        -(_)-"<<endl;
    cout<<"       \\  ~Oo~___      / \\"<<endl;
    cout<<"          (..)  |\\"<<endl;
    cout<<"____________|_|_|____________"<<endl;
    cout<<"...\"Have you mooed today?\"..."<<endl;
}

void printNotSupported(const std::string& hint, const std::string& workaround) {
    cout << RED << "[没有...没有那个东西啦]" << hint << RESET << endl;
    if (!workaround.empty()) {
        cout << YELLOW << workaround << RESET << endl;
    }
    cout << CYAN << "真是杂鱼~" << RESET << endl;
}

std::string escapeArg(const std::string& arg) {
    std::string escaped = "'";
    for (char c : arg) {
        if (c == '\'') escaped += "'\\''";
        else escaped += c;
    }
    escaped += "'";
    return escaped;
}

std::string buildPacmanCommand(const std::string& cmd,
                                const std::vector<std::string>& args) {
    static const std::map<std::string, std::string> DIRECT = {
        {"update", "pacman -Sy"},
        {"upgrade", "pacman -Su"},
        {"full-upgrade", "pacman -Syu"},
        {"clean", "pacman -Scc"},
        {"autoclean", "pacman -Sc"},
        {"autoremove", "pacman -Rns $(pacman -Qdtq)"},
        {"autopurge", "pacman -Rns $(pacman -Qdtq)"},
        {"-h", "pacman -h"},
        {"--help", "pacman -h"},
        {"-v", "pacman -V"},
        {"--version", "pacman -V"},
        {"search", "pacman -Ss"},
        {"show", "pacman -Si"},
        {"download", "pacman -Sw"},
        {"purge", "pacman -Rns"},
    };

    auto it = DIRECT.find(cmd);
    if (it != DIRECT.end()) {
        std::string pacman = it->second;
        for (const auto& a : args) pacman += " " + escapeArg(a);
        return pacman;
    }

    if (cmd == "remove") {
        bool purge = std::find(args.begin(), args.end(), "--purge") != args.end();
        std::string pacman = "pacman -R";
        if (purge) pacman += "ns";
        for (const auto& a : args) {
            if (a == "--purge") continue;
            pacman += " " + escapeArg(a);
        }
        return pacman;
    }

    if (cmd == "install" || cmd == "reinstall") {
        std::string pacman = "pacman -S";
        for (const auto& a : args) {
            if (a == "-y" || a == "--yes") pacman += " --noconfirm";
            else if (a == "-d" || a == "--download-only") return "pacman -Sw";
            else if (a == "--no-upgrade") pacman += " --needed";
            else if (a == "--reinstall") continue;
            else pacman += " " + escapeArg(a);
        }
        return pacman;
    }

    return "";
}





bool isReadOnly(const std::string& cmd) {
    static const std::vector<std::string> readOnlyCmds = {
        "moo", "-h", "--help", "-v", "--version",
        "search", "show", "download",
        "changelog", "source", "edit-sources", "list", "satisfy",
        "--fix-broken", "--no-install-recommends",
        "-t", "--target-release", "-a", "--architecture"
    };
    return std::find(readOnlyCmds.begin(), readOnlyCmds.end(), cmd) != readOnlyCmds.end();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout<<R"(
aptman 1.1.4.514 (amd64)
用法： apt [选项] 命令

命令行软件包管理器 apt 提供软件包搜索，管理和信息查询等功能。
它提供的功能与其他 APT 工具相同（像 apt-get 和 apt-cache），
但是默认情况下被设置得更适合交互。

常用命令：
list - 根据名称列出软件包
search - 搜索软件包描述
show - 显示软件包细节
install - 安装软件包
reinstall - 重新安装软件包
remove - 移除软件包
autoremove - 自动卸载所有不再使用的软件包
update - 更新可用软件包列表
upgrade - 通过 安装/升级 软件来更新系统
full-upgrade - 通过 卸载/安装/升级 来更新系统
edit-sources - 编辑软件源信息文件
modernize-sources - 将 .list 文件现代化并改写为 .sources 文件
satisfy - 使系统满足依赖关系字符串
                                 )"<<YELLOW<<"本 APT 具有超级牛力。"<<endl;
        return 1;
    }

    std::string cmd0 = argv[1];
    if (geteuid() != 0 && !isReadOnly(cmd0)) {
        cerr<<RED<<"杂鱼!用root才配见我!"<<endl;
        return -1;
    }

    if (cmd0=="moo") {
        if (argc>2&&string(argv[2])=="moo") {
            if (argc>3&&string(argv[3])=="moo") {
                moomoomoo();
                return 0;
            }
            moomoo();
            return 0;
        }
        moo();
        return 0;
    }

    std::string cmd = cmd0;
    std::vector<std::string> args(argv + 2, argv + argc);

    // 3-无对照 的命令
    if (cmd=="changelog") { printNotSupported("arch可没有什么changelog", "变通方法:从AUR安装asp 然后使用`asp log`命令查看历史哦~"); return 0; }
    if (cmd=="source") { printNotSupported("arch可没有什么source", ""); return 0; }
    if (cmd=="edit-sources") { printNotSupported("arch可不能这样换源哦~", "变通方法:用你*爱*的编辑器编辑`/etc/pacman.d/mirrorlist`"); return 0; }
    if (cmd=="list") { printNotSupported("arch可不支持列表查看", "变通方法:从AUR安装asp 然后使用`asp list-*`命令查看列表哦~"); return 0; }
    if (cmd=="satisfy") { printNotSupported("arch可没有什么satisfy", ""); return 0; }
    if (cmd=="--fix-broken") { printNotSupported("arch安装失败了就回滚了哦~", ""); return 0; }
    if (cmd=="--no-install-recommends") { printNotSupported("arch不支持自动安装推荐依赖哦~ *依赖都是强制暗转的* 推荐依赖仅作为提示", ""); return 0; }
    if (cmd=="-t"||cmd=="--target-release") { printNotSupported("arch是滚动更新的 可不能想来就来哦~", ""); return 0; }
    if (cmd=="-a"||cmd=="--architecture") { printNotSupported("arch自己就能处理好架构 让pacman自己来...", ""); return 0; }

    std::string pacman = buildPacmanCommand(cmd, args);
    if (pacman.empty()) {
        std::cout << RED << "Unknown command: " << cmd << RESET << "\n";
        return 1;
    }

    std::cout << GREEN << "Converted: " << RESET << pacman << RESET << "\n";
    return system(pacman.c_str()) ? 1 : 0;
}

