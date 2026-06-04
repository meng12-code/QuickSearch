@echo off
qmake QuickSearch.pro
if %errorlevel% neq 0 (
    echo qmake 失败！
    pause
    exit /b 1
)

mingw32-make -j8
if %errorlevel% neq 0 (
    echo 编译失败！
    pause
    exit /b 1
)

echo 编译成功，正在打包...
cd release
windeployqt QuickSearch.exe
echo 打包完成！
start .
pause