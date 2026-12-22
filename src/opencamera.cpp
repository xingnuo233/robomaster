#include<iostream>
#include<opencv2/opencv.hpp>
int main()
{
    int width=0;
    int height=0;
    std::cout<<"请输入摄像头分辨率宽度和高度"<<std::endl;
    std::cin>>width>>height;
    std::string Gpip="libcamerasrc ! video/x-raw,width="+std::to_string(width)+",height="+std::to_string(height)+",format=NV12 ! " "videoconvert ! video/x-raw,format=BGR !" 
    "appsink drop=1 max-buffers=1 sync=0";
    cv::VideoCapture cap(Gpip,cv::CAP_GSTREAMER);
    if(!cap.isOpened())
    {
        std::cout << "打开失败" << std::endl;
        return -1;
    }
    cv::Mat a;
    cv::Mat frame;
    cv::Mat hsv,red_mask1,red_mask2,blue_maske,red_mask;
    while (true)
    {
        cap>>a;
        if(a.empty())
        {
            std::cout<<"读取失败"<<std::endl;
            break;
        }
        cv::imshow("camera",a);


        
        cv::cvtColor(a, hsv, cv::COLOR_BGR2HSV);
        cv::inRange(hsv, cv::Scalar(0, 120, 220), cv::Scalar(10, 255, 255), red_mask1);
        cv::inRange(hsv,cv::Scalar(170, 120, 220), cv::Scalar(180, 255, 255), red_mask2);
        cv::bitwise_or(red_mask1, red_mask2, red_mask);
        cv::imshow("red_mask",red_mask);
        
        
        
        // cv::Mat gray;
        // cap.read(frame);
        // cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        // cv::imshow("gray",gray);


        // cv::Mat erzhihua;
        // cv::threshold(gray,erzhihua,0, 255,cv::THRESH_BINARY | cv::THRESH_OTSU);
        // cv::imshow("erzhihua",erzhihua);
        // if(cv::waitKey(1)==27)
        {
            break;
        }
    }

}