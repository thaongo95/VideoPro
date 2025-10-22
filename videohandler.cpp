#include "videohandler.h"
#include "imageprovider.h"
#include <QDebug>

VideoHandler::VideoHandler(VideoImageProvider *provider, QObject *parent)
    : QObject(parent), m_provider(provider)
{
    connect(&m_timer, &QTimer::timeout, this, &VideoHandler::updateFrame);

}

VideoHandler::~VideoHandler() {
    stop();
}

void VideoHandler::openVideo(const QString &path) {
    m_cap.open(path.toStdString());
    if (!m_cap.isOpened())
        qWarning() << "Failed to open video:" << path;
    m_totalFrames = m_cap.get(cv::CAP_PROP_FRAME_COUNT);
    m_fps = m_cap.get(cv::CAP_PROP_FPS);
    double durationSec = (m_fps > 0) ? m_totalFrames / m_fps : 0.0;
    m_totalTime = formatTime(durationSec);
    qWarning() << "<<<<<<<<<<" << m_fps;
    qDebug() << "OpenCV version:" << CV_VERSION;
    emit timeChanged();
}

void VideoHandler::start() {
    if (m_cap.isOpened())
        m_timer.start(1000/m_fps);
}

void VideoHandler::stop() {
    m_timer.stop();
    m_cap.release();
}
void VideoHandler::seek(double ratio) {
    if (!m_cap.isOpened() || m_totalFrames <= 0)
        return;

    ratio = std::clamp(ratio, 0.0, 1.0);
    int targetFrame = static_cast<int>(m_totalFrames * ratio);

    m_cap.set(cv::CAP_PROP_POS_FRAMES, targetFrame);
    qWarning() << "=>>>>>>" << targetFrame << "<<<<<<<<<<" << m_totalFrames;
}

void VideoHandler::contourBox()
{
    isContourBox = true;

}
void VideoHandler::updateFrame() {
    cv::Mat frame;
    if (!m_cap.read(frame)) {
        stop();
        return;
    }
    if(isContourBox){
        detector detect_;
        frame = detect_.contourDetect(frame);
    }
    //cv::cvtColor(frame, frame, cv::COLOR_BGR2HSV);
    double ms = m_cap.get(cv::CAP_PROP_POS_MSEC);
    m_currentTime = formatTime(ms/1000.0);
    emit timeChanged();

    double currentFrame = m_cap.get(cv::CAP_PROP_POS_FRAMES);
    m_progress = (m_totalFrames > 0) ? currentFrame / m_totalFrames : 0.0;
    //qDebug() << "Progress:" << m_progress << ">>>>" << m_totalFrames;
    //qDebug() << "Progress:" << m_progress << "..." << currentFrame;
    emit progressChanged();

    QImage img = matToImage(frame);
    m_provider->setFrame(img);   // send to image provider
    emit frameUpdated();         // notify QML to refresh
}

QImage VideoHandler::matToImage(const cv::Mat &mat) {
    if (mat.empty()) return QImage();

    cv::Mat rgb;
    if (mat.channels() == 3)
        cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
    else if (mat.channels() == 1)
        cv::cvtColor(mat, rgb, cv::COLOR_GRAY2RGB);
    else
        rgb = mat;

    return QImage((const uchar*)rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888).copy();
}

QString VideoHandler::formatTime(double seconds)
{
    int totalSec = static_cast<int>(seconds);
    int h = totalSec / 3600;
    int m = (totalSec%3600)/60;
    int s = totalSec%3600;
    if (h > 0)
        return QString("%1:%2:%3")
            .arg(h, 2, 10, QChar('0'))
            .arg(m, 2, 10, QChar('0'))
            .arg(s, 2, 10, QChar('0'));
    else
        return QString("%1:%2")
            .arg(m, 2, 10, QChar('0'))
            .arg(s, 2, 10, QChar('0'));
}
