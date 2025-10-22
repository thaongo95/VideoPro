#ifndef DETECTOR_H
#define DETECTOR_H
#include <opencv2/dnn/dnn.hpp>
#include <opencv2/opencv.hpp>
#include <QCoreApplication>
class detector
{
public:
    detector();
    cv::Mat yolov5(const cv::Mat& image);
    cv::Mat contourDetect(const cv::Mat& image);

private:
    cv::dnn::Net m_net;
};

#endif // DETECTOR_H
