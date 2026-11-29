#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

// 结果图统一输出到这个目录（相对于运行时的当前工作目录）
static const char* kOutDir = "results";

// ------------------------------------------------------------
// 任务一：颜色分割 + 外接矩形
//   输入 src：3 通道 BGR 原图（253x134）
//   返回：画好框的结果图
//   步骤提示（详见文档第 3 节）：
//     1) BGR -> HSV
//     2) 用 inRange 分别得到"蓝色掩膜"和"红色掩膜"
//     3) 形态学开运算去掉零散噪点
//     4) findContours 找轮廓 -> 过滤太小的轮廓
//     5) minAreaRect 求最小外接矩形（倾斜目标用这个才贴合）
//     6) 蓝色画黄色框，红色画绿色框（注意 Scalar 是 BGR 顺序！）
// ------------------------------------------------------------
cv::Mat task1(const cv::Mat& src) {
    cv::Mat dst = src.clone();
    
    cv::Mat img = cv::imread("images/2.png",cv::IMREAD_COLOR);
    std::cout << img.cols << "x" << img.rows << "\n";
    // TODO 1-1：转 HSV
    cv::Mat hsv;
    cv::cvtColor(dst,hsv,cv::COLOR_BGR2HSV);

    // TODO 1-3：生成红色掩膜（红色跨 H=0 两端，需要两段阈值 + bitwise_or）
    cv::Mat maskBlue;
    cv::inRange(hsv,cv::Scalar(90,120,80),cv::Scalar(130,255,255),maskBlue);
    cv::Mat Redm1, Redm2, maskRed;
    cv::inRange(hsv,cv::Scalar(0,120,80),cv::Scalar(10,255,255),Redm1);
    cv::inRange(hsv,cv::Scalar(180,120,80),cv::Scalar(180,255,255),Redm2);
    cv::bitwise_or(Redm1,Redm2,maskRed);
    
    // TODO 1-4：形态学开运算
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT,cv::Size(3,3));
    cv::morphologyEx(maskBlue,maskBlue,cv::MORPH_OPEN,kernel);
    cv::morphologyEx(maskRed,maskRed,cv::MORPH_OPEN,kernel);
    
    // TODO 1-5：找轮廓、过滤面积过小的轮廓
    std::vector<std::vector<cv::Point>> blue_contours,red_contours;
    std::vector<cv::Vec4i>hierarchy;
    cv::findContours(maskBlue.clone(),blue_contours,hierarchy,cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
    cv::findContours(maskRed.clone(),red_contours,hierarchy,cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
    double min_area=50.0;
    for(size_t i=0;i<blue_contours.size();++i)
    {
        if(cv::contourArea(blue_contours[i])<min_area)
        {
            continue;
        }
    
        // TODO 1-6：求最小外接矩形并画框（蓝->黄 (0,255,255)，红->绿 (0,255,0)）
        cv::RotatedRect rr = cv::minAreaRect(blue_contours[i]);
        cv::Point2f pts[4];
        rr.points(pts);
        for(int j=0;j<4;++j)
        {
            cv::line(dst,pts[j],pts[(j+1)%4],cv::Scalar(0,255,255),2,cv::LINE_AA);
        }
    }

    for(size_t i=0;i<red_contours.size();++i)
    {
        if(cv::contourArea(red_contours[i])<min_area)
        {
            continue;
        }
        cv::RotatedRect rr = cv::minAreaRect(red_contours[i]);
        cv::Point2f pts[4];
        rr.points(pts);
        for(int j=0;j<4;++j)
        {
            cv::line(dst,pts[j],pts[(j+1)%4],cv::Scalar(0,255,0),2,cv::LINE_AA);
        }
    }
    // TODO 1-7:
    std::string save_path = "results/results_task1.png";
    cv::imwrite(save_path,dst);
    std::cout << "[task1] 处理完成，已保存至:"<<save_path<<"\n";
    return dst;
}

// ------------------------------------------------------------
// 任务二：暗光下的装甲板灯条检测
//   输入 src：3 通道 BGR 原图（1280x1024，非常暗，平均亮度约 15/255）
//   注意：灯条的"芯"是过曝的白色，外圈是橙红色光晕；
//         图里还有白色数字"4"、白色横条 LED、地面红色倒影等干扰。
//   步骤提示（详见文档第 4 节）：
//     1) （可选）gamma 提亮，只为了人眼看清楚，检测不必依赖它
//     2) 用"亮 + 暖"两个条件做与运算得到掩膜：R 高 且 R 明显大于 B
//     3) 形态学闭运算把光晕连成一条 + 开运算去噪点
//     4) findContours
//     5) 几何筛选：灯条是细长竖条 -> 高/宽 在 1.5~10 之间，高度不能太矮
//     6) 画框（可用 minAreaRect 贴合略微倾斜的灯条）
//     7) （进阶，可选）把左右成对的灯条合并成一个"装甲板"框
// ------------------------------------------------------------
cv::Mat task2(const cv::Mat& src) {
    cv::Mat dst = src.clone();

    cv::Mat img = cv::imread("images/3.jpg",cv::IMREAD_COLOR);

    // TODO 2-1：（可选）gamma 提亮
    // cv::Mat lut(1,255,CV_8U);
    // for(int i=0;i<256;++i)
    // {
    //     lut.at<uchar>(i) = cv::saturate_cast<uchar>(std::pow(i/255.0,0.4)*255);
    // }
    
    // TODO 2-2：拆通道 / 转 HSV，生成"亮且暖"的掩膜
    std::vector<cv::Mat> ch;
    cv::split(img,ch);
    cv::Mat B=ch[0];
    cv::Mat G=ch[1];
    cv::Mat R=ch[2];
    
    // “亮” 掩膜需要单独对R通道提亮
    cv::Mat bright_mask;
    cv::threshold(R,bright_mask,170,255,cv::THRESH_BINARY); 

    //“暖” 掩膜需要计算R-B 
    cv::Mat diff;
    cv::subtract(R,B,diff);

    cv::Mat warm_mask;
    cv::threshold(diff,warm_mask,40,255,cv::THRESH_BINARY);

    cv:: Mat mask;
    cv::bitwise_and(bright_mask,warm_mask,mask);
    
    // TODO 2-3：形态学处理

    cv::Mat kernel_close=cv::getStructuringElement(cv::MORPH_RECT,cv::Size(3,9));
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel_close);

    cv::Mat kernel_open=cv::getStructuringElement(cv::MORPH_RECT,cv::Size(3,3));
    cv::morphologyEx(mask,mask,cv::MORPH_OPEN,kernel_open);
    
    // TODO 2-4..2-5：找轮廓 + 几何筛选
    std::vector<std::vector<cv::Point>>contours;
    cv::findContours(mask,contours,cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
    int valid_light_count=0;
    for(size_t i=0;i<contours.size();++i)
    {
        if(cv::contourArea(contours[i])<20)
        {
            continue;
        }
        cv::RotatedRect rr=cv::minAreaRect(contours[i]);
        float w=rr.size.width;
        float h=rr.size.height;
        if(w>h)
        {
            std::swap(w,h);
        }
        float ratio =h/w;
        if(ratio>=1.5 && ratio<=10.0 && h>=15.0)
        {
            // TODO 2-6：画框（建议绿色），可加标号

            cv::Point2f pts[4];
            rr.points(pts);
            for(int j=0;j<4;++j)
            {
                cv::line(dst,pts[j],pts[(j+1)%4],cv::Scalar(0,255,0),2,cv::LINE_AA);
            }
            valid_light_count++;
            std::string text=std::to_string(valid_light_count);
            cv::putText(dst,text,pts[1],cv::FONT_HERSHEY_SIMPLEX,0.6,cv::Scalar(0,255,0),2);
        }
    }
    std::cout << "[task2] 处理完成，已保存至:results/results_task2.png\n";
    return dst;
}

int main(int argc, char** argv) {
    // 允许从命令行传图片路径，默认用工程里的 images/ 目录。
    // 这样无论从哪个目录运行、还是在别人的电脑上编译，都好用。
    const std::string path1 = (argc > 1) ? argv[1] : "images/2.png";
    const std::string path2 = (argc > 2) ? argv[2] : "images/3.jpg";

    cv::Mat img1 = cv::imread(path1, cv::IMREAD_COLOR);
    if (img1.empty()) {
        std::cerr << "读图失败: " << path1 << "\n"
                  << "  检查：文件是否存在？路径是否含中文？当前工作目录对不对？\n";
        return -1;
    }
    cv::Mat img2 = cv::imread(path2, cv::IMREAD_COLOR);
    if (img2.empty()) {
        std::cerr << "读图失败: " << path2 << "\n";
        return -1;
    }
    std::cout << "task1 图像: " << img1.cols << "x" << img1.rows << "\n";
    std::cout << "task2 图像: " << img2.cols << "x" << img2.rows << "\n";

    cv::Mat out1 = task1(img1);
    cv::Mat out2 = task2(img2);

    if (!cv::imwrite(std::string(kOutDir) + "/result_task1.png", out1))
        std::cerr << "保存失败 results/result_task1.png（目录不存在？）\n";
    if (!cv::imwrite(std::string(kOutDir) + "/result_task2.png", out2))
        std::cerr << "保存失败 results/result_task2.png（目录不存在？）\n";

    std::cout << "结果已保存到 " << kOutDir << "/ 目录\n";
    return 0;
}
