# 🚀 QuickSearch

**一个轻量级、美观实用的 Windows 桌面快速搜索工具**，基于 **Qt 6** 开发。

支持多搜索引擎切换、高级搜索语法、自定义预设按钮、搜索历史等功能，帮助你快速启动各类搜索。

![界面截图](screenshots/main.png)

## ✨ 主要特性

- ✅ 支持 **Google、Bing** 等多种搜索引擎（支持自定义添加）
- ✅ 丰富的**预设搜索按钮**（可自定义）
- ✅ 完整支持 Google 高级搜索语法（`site:`、`filetype:`、`after:`、`intitle:` 等）
- ✅ 智能保存**搜索历史**（最多 100 条，持久化存储）
- ✅ 一键打开浏览器搜索 + 一键复制搜索链接
- ✅ 现代化简洁界面 + FlowLayout 响应式布局
- ✅ 轻量便携，无需安装

## 📥 下载

前往 [Releases 页面](https://github.com/你的用户名/QuickSearch/releases) 下载最新版 `QuickSearch.exe`

## 🖼️ 界面预览

![QuickSearch 界面](screenshots/main.png)

## 🛠️ 构建方法

### 环境要求

- Qt 6.8 或更高版本
- Qt Creator（强烈推荐）
- MinGW 编译套件（Windows）

### 编译步骤

```bash
# 1. 克隆仓库
git clone https://github.com/你的用户名/QuickSearch.git
cd QuickSearch

# 2. 使用 Qt Creator 打开 QuickSearch.pro 项目文件即可直接编译

# 或使用命令行（Windows）：
qmake QuickSearch.pro
mingw32-make -j8