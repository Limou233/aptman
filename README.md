# aptman

把 apt 命令转换成 pacman 命令的小玩意。

## 特性

- 直接对照 apt → pacman 命令（update/upgrade/install/remove 等）
- 翻译结果带彩色输出，直观可见
- 内置彩蛋：`aptman moo` 看牛 🐄

## 使用

```bash
# 编译
chmod +x build.sh
./build.sh

# 运行（需 root）
sudo ./build/aptman update
sudo ./build/aptman install neovim
```

## 安装

```bash
./build.sh --install   # 安装到 /usr/local/bin/aptman
```

## 构建选项

| 选项 | 说明 |
|------|------|
| `--debug` | Debug 模式编译 |
| `--clean` | 清理后重新构建 |
| `--install` | 安装到 `/usr/local/bin/aptman` |

## 声明

> 本项目大部分代码由 AI 生成。
> 不保证命令转换 100% 正确，使用时请留意输出。
