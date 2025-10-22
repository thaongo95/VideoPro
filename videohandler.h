#pragma once
#include <QObject>
#include <QImage>
#include <QTimer>
#include <opencv2/opencv.hpp>
#include "detector.h"

class VideoImageProvider; // forward declare

class VideoHandler : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString currentTime READ currentTime NOTIFY timeChanged FINAL)
    Q_PROPERTY(QString totalTime READ totalTime NOTIFY timeChanged FINAL)
    Q_PROPERTY(double progress READ progress NOTIFY progressChanged)

public:
    explicit VideoHandler(VideoImageProvider *provider, QObject *parent = nullptr);
    ~VideoHandler();

    Q_INVOKABLE void openVideo(const QString &path);
    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void seek(double ratio);
    Q_INVOKABLE void contourBox();

    QString currentTime() const {return m_currentTime;}
    QString totalTime() const {return m_totalTime;}
    double progress() const {return m_progress;}

signals:
    void frameUpdated();
    void timeChanged();
    void progressChanged();

private slots:
    void updateFrame();

private:
    QImage matToImage(const cv::Mat &mat);
    QString formatTime(double seconds);

    cv::VideoCapture m_cap;
    QTimer m_timer;
    QString m_currentTime, m_totalTime;
    double m_progress{0.0};
    double m_totalFrames {0.0};
    double m_fps{0.0};
    VideoImageProvider *m_provider;
    double counter{0};
    bool isContourBox{false};
};
