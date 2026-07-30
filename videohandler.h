#pragma once
#include <QObject>
#include <QImage>
#include <QTimer>
#include <QTime>
#include <opencv2/opencv.hpp>
#include "detector.h"

class VideoImageProvider; // forward declare

class VideoHandler : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString currentTime READ currentTime NOTIFY timeChanged FINAL)
    Q_PROPERTY(QString totalTime READ totalTime NOTIFY timeChanged FINAL)

    Q_PROPERTY(double progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(bool isRecording READ isRecording NOTIFY isRecordingChanged FINAL)

    Q_PROPERTY(double mergeVideoProgress READ mergeVideoProgress WRITE setMergeVideoProgress NOTIFY mergeVideoProgressChanged FINAL)

public:
    explicit VideoHandler(VideoImageProvider *provider, QObject *parent = nullptr);
    ~VideoHandler();

    Q_INVOKABLE void openVideo(const QString &path);
    Q_INVOKABLE void start();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void seek(double ratio);
    Q_INVOKABLE void contourBox();
    Q_INVOKABLE void getFrameAt(const double& ratio);

    Q_INVOKABLE void cutFrame(const int& startFrame, const int& endFrame, const QString& videoName);
    Q_INVOKABLE void cutTime(const QString& startTime, const QString& endTime, const QString& videoName);
    Q_INVOKABLE void cutRatio(const double& startRatio, const double& endRatio, const QString& videoName);

    Q_INVOKABLE void cutFrameFfmpeg(const int& startFrame, const int& endFrame, const QString& videoName);
    Q_INVOKABLE void cutTimeFfmpeg(const QString& startTime, const QString& endTime, const QString& videoName);
    Q_INVOKABLE void cutRatioFfmpeg(const double& startRatio, const double& endRatio, const QString& videoName);

    Q_INVOKABLE void startMergeVideos(const QStringList &paths, const QString& name);
    Q_INVOKABLE void setVideoProgress(const double &value){
        setMergeVideoProgress(value);
    }

    Q_INVOKABLE void startRecord();
    Q_INVOKABLE void stopRecord();

    QString currentTime() const {return m_currentTime;}
    QString totalTime() const {return m_totalTime;}
    double progress() const {return m_progress;}
    bool isRecording() const {return m_isRecording;}
    double mergeVideoProgress() const {return _mergeVideoProgress;}
    void setMergeVideoProgress(double value){
        if (_mergeVideoProgress == value) return;
        _mergeVideoProgress = value;
        emit mergeVideoProgressChanged();
    }

signals:
    void frameUpdated();
    void timeChanged();
    void progressChanged();
    void isRecordingChanged();
    void mergeVideoProgressChanged();

private slots:
    void updateFrame();

private:
    QImage matToImage(const cv::Mat &mat);
    QString formatTime(double seconds);
    int reFormatTime(QString time);
    void mergeVideos(const QStringList& paths, const QString& name);

    cv::VideoCapture m_cap;
    cv::VideoWriter m_write;

    QString m_inputPath;
    QTimer m_timer;
    QString m_currentTime, m_totalTime;
    double m_progress{0.0};

    double m_totalFrames {0.0};
    double m_fps{0.0};

    double _mergeVideoProgress{0.0};
    int frane_width, frame_height;
    VideoImageProvider *m_provider;
    double counter{0};
    bool isContourBox{false};
    bool m_isRecording{false};
};
