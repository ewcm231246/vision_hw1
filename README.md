# 视觉第一次作业 —— 图像目标检测

RoboMaster 视觉组第一次作业，用 OpenCV 完成两个子任务：

| 子任务 | 内容 | 图片 |
| --- | --- | --- |
| 任务一 | 用**黄色**框出蓝色矩形，用**绿色**框出红色矩形 | `images/2.png` |
| 任务二 | 识别**装甲板灯条**并框选（方法不限） | `images/3.jpg` |

## 目录结构

```
vision_hw1/
├── CMakeLists.txt
├── README.md
├── .vscode/                # VS Code 配置（CMake Tools / IntelliSense / 调试）
├── src/main.cpp            # 主程序（含待实现的两个函数）
├── images/                 # 测试图像
│   ├── 2.png
│   └── 3.jpg
└── results/                # 结果图像输出目录
```

## 编译（WSL2 / Ubuntu）

环境：Ubuntu 26.04、g++ 15.2、CMake 4.2、OpenCV 4.10（`libopencv-dev` 已安装）

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/vision_hw1
```

VS Code 里：装 **CMake Tools** 扩展 → `CMake: Configure` → 状态栏 Build → `F5` 调试（需 gdb）
或直接 `Ctrl+Shift+B`（对应 `.vscode/tasks.json` 里的 build 任务）

## 运行

```bash
./build/vision_hw1                    # 使用默认路径 images/2.png、images/3.jpg
./build/vision_hw1 图片1.png 图片2.jpg  # 也可以自己传路径
```

结果写入 `results/result_task1.png` 和 `results/result_task2.png`。

> WSL 下建议用 `imwrite` 看图，而不是 `imshow`（无显示环境会崩）：
> 在 VS Code 资源管理器里点开 PNG 即可预览。

## 实现思路

- 任务一：BGR→HSV → `inRange` 颜色阈值（红色跨 H=0/180，需两段）→ 形态学 → `findContours` → `minAreaRect` → 画框
- 任务二：取 R 通道与 (R−B) 做"亮 + 暖"双阈值 → 形态学 → 轮廓 → 按"细长竖条"几何特征筛选 → 画框

## 说明

`src/main.cpp` 中两个 `taskN()` 函数留有 TODO，需自行实现检测逻辑（作业要求独立完成）

## 自我反思
由于我视觉基础为零，所以这次作业是由AI搭建的框架（就那些TODO），然后读图、转hsv、生成掩膜等是我跟着AI边写边学的，不算是完全脱离AI。但在这次作业里我也学到了以上知识点的语法，含义以及各参数的意义和调试（在任务二中，我首次编译出结果图后发现地面上的红色反光也被框了起来，我当即想到可能是“亮”掩膜的数值可能不太好，于是将“亮”掩膜的阈值从120改为170，再次编译发现问题解决）

但未能真正独自完成作业确实是我自身能力的不足，我会再此后继续学习视觉知识，努力提升