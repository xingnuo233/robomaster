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
    cv::Mat gray;
    cv::Mat erzhihua;
    cv::Mat hsv,red_mask1,red_mask2,blue_mask,red_mask;
    std::vector<cv::Mat> BGR;
    cv::Mat max,red_gray,blue_gray;
    cv::Mat huang_gray;
    while (true)
    {
        cap>>a;
        if(a.empty())
        {
            std::cout<<"读取失败"<<std::endl;
            break;
        }
        cv::imshow("camera",a);


         cv::split(a,BGR);
        //红色
        //cv::max(BGR[0],BGR[1],max);
        //cv::subtract(BGR[2],max,red_gray);
        cv::subtract(BGR[2], BGR[0], red_gray);
        cv::subtract(BGR[1], BGR[0],  huang_gray);
        cv::bitwise_and(red_gray,huang_gray,gray);
        cv::threshold(gray,erzhihua,60,255,cv::THRESH_BINARY);
        // cv::Mat element = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 12));
        // cv::morphologyEx(erzhihua, erzhihua, cv::MORPH_CLOSE, element);
        cv::imshow("red_gray",gray);
        cv::imshow("erzhihua",erzhihua);

        
        // cv::cvtColor(a, hsv, cv::COLOR_BGR2HSV);
        // cv::inRange(hsv, cv::Scalar(0, 120, 220), cv::Scalar(10, 255, 255), red_mask1);
        // cv::inRange(hsv,cv::Scalar(170, 120, 220), cv::Scalar(180, 255, 255), red_mask2);
        // cv::bitwise_or(red_mask1, red_mask2, red_mask);
        // cv::imshow("red_mask",red_mask);
        
        
        
        // cv::Mat gray;
        // cap.read(frame);
        // cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        // cv::imshow("gray",gray);


        // cv::Mat erzhihua;
        // cv::threshold(gray,erzhihua,0, 255,cv::THRESH_BINARY | cv::THRESH_OTSU);
        // cv::imshow("erzhihua",erzhihua);
        if(cv::waitKey(1)==27)
        {
            break;
        }
    }

}