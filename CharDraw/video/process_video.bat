@echo off
setlocal enabledelayedexpansion

rem 定义视频文件夹路径为当前文件夹
set video_folder=%cd%

rem 获取文件夹中的mp4文件名
for %%f in ("%video_folder%\*.mp4") do (
    set filename=%%~nf
    set filepath=%%f
    rem 处理每个发现的mp4文件
    echo Processing..... %%f

    rem 提取音频为wav格式
    ffmpeg -i "!filepath!" -q:a 0 -map a "!video_folder!\!filename!_audio.wav"

    rem 提取视频帧和获取帧率信息
    ffmpeg -i "!filepath!" -q:v 2 "!video_folder!\!filename!_%%04d.jpg" > "!video_folder!\!filename!.txt" 2>&1

    rem 从ffmpeg输出中提取帧率信息
    findstr /r /c:"fps=" "!video_folder!\!filename!.txt" >> "!video_folder!\!filename!.txt"

    echo %%f Over
)

echo Process Over!
pause