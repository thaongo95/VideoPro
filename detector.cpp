#include "detector.h"
#include <QDebug>
detector::detector() {
    // QString modelPath = QCoreApplication::applicationDirPath() + "/models/yolov5s.onnx";
    // m_net = cv::dnn::readNetFromONNX(modelPath.toStdString());

}

cv::Mat detector::yolov5(const cv::Mat& frame)
{
    cv::Mat image;

    cv::resize(frame, image, cv::Size(640, 640));
    cv::Mat blob = cv::dnn::blobFromImage(image, 1/255.0, cv::Size(640, 640), cv::Scalar(), true, false);
    m_net.setInput(blob);
    cv::Mat output = m_net.forward();

    float* data = (float*)output.data;
    const int dimensions= 85;
    const int rows = output.size[1];
    for (int i=0; i<rows; ++i){
        float confidence = data[4];
        qDebug() << confidence;
        if (confidence >= 0.5){
            float* classes_ccores = data +5;
            cv::Mat scores(1, 80, CV_32FC1, classes_ccores);
            cv::Point classIdPoint;
            double maxClassScore;
            cv::minMaxLoc(scores, 0, &maxClassScore, 0, &classIdPoint);
            if (maxClassScore > 0.5 && classIdPoint.x == 0) { // class 0 = "person"
                int centerX = (int)(data[0] * image.cols);
                int centerY = (int)(data[1] * image.rows);
                int width   = (int)(data[2] * image.cols);
                int height  = (int)(data[3] * image.rows);

                int left = centerX - width / 2;
                int top = centerY - height / 2;

                rectangle(image, cv::Rect(left, top, width, height), cv::Scalar(0, 255, 0), 2);
                putText(image, "Person", cv::Point(left, top - 5), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255,255,255), 1);
            }
            if (maxClassScore > 0.5 && classIdPoint.x == 1) { // class 0 = "person"
                int centerX = (int)(data[0] * image.cols);
                int centerY = (int)(data[1] * image.rows);
                int width   = (int)(data[2] * image.cols);
                int height  = (int)(data[3] * image.rows);

                int left = centerX - width / 2;
                int top = centerY - height / 2;

                rectangle(image, cv::Rect(left, top, width, height), cv::Scalar(0, 255, 0), 2);
                putText(image, "Person2", cv::Point(left, top - 5), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255,255,255), 1);
            }
            if (maxClassScore > 0.5 && classIdPoint.x == 2) { // class 0 = "person"
                int centerX = (int)(data[0] * image.cols);
                int centerY = (int)(data[1] * image.rows);
                int width   = (int)(data[2] * image.cols);
                int height  = (int)(data[3] * image.rows);

                int left = centerX - width / 2;
                int top = centerY - height / 2;

                rectangle(image, cv::Rect(left, top, width, height), cv::Scalar(0, 255, 0), 2);
                putText(image, "Person3", cv::Point(left, top - 5), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255,255,255), 1);
            }
        }
        data += dimensions;
    }
    return image;
}

cv::Mat detector::contourDetect(const cv::Mat &image)
{
    cv::Mat gray;cv::RNG randomColor;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, gray, cv::Size(5,5), 1.5);
    cv::Canny(gray, gray, 50, 200);

    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(gray, contours, hierarchy, cv::RETR_TREE, cv::CHAIN_APPROX_SIMPLE);
    cv::Mat result = cv::Mat::zeros( image.size(), CV_8UC3 );
    std::vector<std::vector<cv::Point> > contours_poly( contours.size() );
    std::vector<cv::Rect> boundRect( contours.size() );
    for( size_t i = 0; i < contours.size(); i++ )
    {
        double area = cv::contourArea(contours[i]);
        if (area>500){
            cv::approxPolyDP( contours[i], contours_poly[i], 3, true );
            boundRect[i] = boundingRect( contours_poly[i] );
            cv::drawContours( result, contours_poly, (int)i, cv::Scalar(0, 255, 0) );
            cv::rectangle( image, boundRect[i].tl(), boundRect[i].br(), cv::Scalar(0, 255, 0), 2 );
        }
    }
    return image;
}
