#include "videohandler.h"
#include "imageprovider.h"
#include <QDebug>
#include <QProcess>
#include <QString>
#include <thread>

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
    m_inputPath = path;
    updateFrame();
    if (!m_cap.isOpened())
        qWarning() << "Failed to open video:" << path;

    m_fps = m_cap.get(cv::CAP_PROP_FPS);
    frane_width = static_cast<int>(m_cap.get(cv::CAP_PROP_FRAME_WIDTH));
    frame_height = static_cast<int>(m_cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    m_totalFrames = m_cap.get(cv::CAP_PROP_FRAME_COUNT);



    double durationSec = (m_fps > 0) ? m_totalFrames / m_fps : 0.0;
    m_totalTime = formatTime(durationSec);
    emit timeChanged();
}

void VideoHandler::start() {
    if (m_cap.isOpened())
        m_timer.start(1000/m_fps);
}

void VideoHandler::pause()
{
    m_timer.stop();
}

void VideoHandler::stop() {
    m_timer.stop();
    m_cap.release();
    m_write.release();
}
void VideoHandler::seek(double ratio) {
    if (!m_cap.isOpened() || m_totalFrames <= 0)
        return;

    ratio = std::clamp(ratio, 0.0, 1.0);
    int targetFrame = static_cast<int>(m_totalFrames * ratio);

    m_cap.set(cv::CAP_PROP_POS_FRAMES, targetFrame);
    qWarning() << "=>>>>>>" << targetFrame << "<<<<<<<<<<" << m_totalFrames;
    updateFrame();
}

void VideoHandler::contourBox()
{
    isContourBox = true;

}

void VideoHandler::getFrameAt(const double &ratio)
{
    int _frame = static_cast<int>(m_totalFrames*ratio);
    if (!m_cap.isOpened()) return;
    m_cap.set(cv::CAP_PROP_POS_FRAMES, _frame);
    updateFrame();

}

void VideoHandler::cutFrame(const int &startFrame, const int &endFrame, const QString& videoName)
{
    if(m_isRecording){stopRecord();}
    int fourcc = cv::VideoWriter::fourcc('m', 'p', '4', 'v');
    m_write = cv::VideoWriter(videoName.toStdString(), fourcc, m_fps, cv::Size(frane_width, frame_height));
    int currentFrame = startFrame;
    while (currentFrame!=endFrame){
        m_cap.set(cv::CAP_PROP_POS_FRAMES, currentFrame);
        cv::Mat frame;
        m_cap.read(frame);
        m_write.write(frame);
        currentFrame++;
    }
    m_write.release();
}

void VideoHandler::cutTime(const QString &startTime, const QString &endTime, const QString &videoName)
{
    int _start = reFormatTime(startTime);
    int _end = reFormatTime(endTime);
    int start_frame = m_totalFrames*_start/reFormatTime(m_totalTime);
    int end_frame = m_totalFrames*_end/reFormatTime(m_totalTime);
    std::cout << start_frame << "->" << end_frame;
    cutFrame(start_frame, end_frame, videoName);
}

void VideoHandler::cutRatio(const double &startRatio, const double &endRatio, const QString &videoName)
{
    int start_frame = static_cast<int>(m_totalFrames*startRatio);
    int end_frame = static_cast<int>(m_totalFrames*endRatio);
    std::cout << start_frame << "->" << end_frame;
    cutFrame(start_frame, end_frame, videoName);
}

void VideoHandler::cutFrameFfmpeg(const int &startFrame, const int &endFrame, const QString &videoName)
{
    QString ffmpegPath = "ffmpeg";
    double startTime = static_cast<double>(startFrame) / m_fps;
    double endTime   = static_cast<double>(endFrame) / m_fps;
    QStringList args;
    args << "-y"
         << "-i" << m_inputPath
         << "-ss" << QString::number(startTime, 'f', 3) // precise milliseconds
         << "-to" << QString::number(endTime, 'f', 3)
         << "-c" << "copy"
         << videoName;
    QProcess process;
    process.start(ffmpegPath, args);
    process.waitForFinished(-1);
}

void VideoHandler::cutTimeFfmpeg(const QString &startTime, const QString &endTime, const QString &videoName)
{
    QProcess ffmpeg;

    // Build arguments
    QStringList args;
    args << "-y"                             // overwrite output
         << "-i" << m_inputPath                // input
         << "-ss" << QString::number(reFormatTime(startTime))  // start time in seconds
         << "-to" << QString::number(reFormatTime(endTime))    // end time in seconds
         << "-c" << "copy"                   // copy stream, no re-encode
         << videoName;                      // output

    qDebug() << "Running:" << args;

    // Run the process
    ffmpeg.start("ffmpeg", args);
    ffmpeg.waitForFinished(-1);
}

void VideoHandler::cutRatioFfmpeg(const double &startRatio, const double &endRatio, const QString &videoName)
{
    int start_frame = static_cast<int>(m_totalFrames*startRatio);
    int end_frame = static_cast<int>(m_totalFrames*endRatio);
    std::cout << start_frame << "->" << end_frame;
    cutFrameFfmpeg(start_frame, end_frame, videoName);

}
void VideoHandler::startMergeVideos(const QStringList &paths, const QString& name)
{
    // ✅ run merge in background so UI stays responsive
    std::thread([=](){
        mergeVideos(paths, name);
    }).detach();
}

void VideoHandler::mergeVideos(const QStringList &paths, const QString& name)
{
    if (paths.isEmpty()) {
        qWarning() << "❌ No video files provided!";
        return;
    }
    setMergeVideoProgress(0.1);
    cv::VideoCapture cap;
    cv::Mat frame;

    // First video -> detect size and FPS
    cap.open(paths[0].toStdString());
    if (!cap.isOpened()) {
        qWarning() << "❌ Cannot open video:" << paths[0];
        return;
    }

    int width  = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    double fps = cap.get(cv::CAP_PROP_FPS);
    if (fps <= 0) fps = 30.0;

    cv::VideoWriter writer(name.toStdString(),
                           cv::VideoWriter::fourcc('m','p','4','v'),
                           fps,
                           cv::Size(width, height));

    if (!writer.isOpened()) {
        qWarning() << "❌ Cannot open output writer!";
        return;
    }
    setMergeVideoProgress(0.3);
    // 🔥 Merge all videos
    double temp{0.3};
    for (const QString &path : paths) {
        qDebug() << "Processing:" << path;

        cap.open(path.toStdString());
        if (!cap.isOpened()) {
            qWarning() << "⚠️ Fail to open: " << path;
            continue;
        }

        while (cap.read(frame)) {
            if (frame.empty())
                break;

            if (frame.cols != width || frame.rows != height)
                cv::resize(frame, frame, cv::Size(width, height));

            writer.write(frame);
        }
        if (temp<=0.8){
            setMergeVideoProgress(temp+=0.1);
        }
    }
    cap.release();
    writer.release();
    setMergeVideoProgress(1);
    qDebug() << "✅ Merging complete: result.mp4 saved!";
}

void VideoHandler::startRecord()
{
    m_isRecording = true;
    counter++;
    int fourcc = cv::VideoWriter::fourcc('m', 'p', '4', 'v');
    m_write = cv::VideoWriter("output"+ std::to_string(counter) +".mp4", fourcc, m_fps, cv::Size(frane_width, frame_height));
}

void VideoHandler::stopRecord()
{
    m_isRecording = false;
    m_write.release();
}
void VideoHandler::updateFrame() {
    cv::Mat frame;
    if (!m_cap.read(frame)) {
        stop();
        return;
    }
    if (m_isRecording){
        m_write.write(frame);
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
    m_provider->setFrame(img);
    emit frameUpdated();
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
    int s = totalSec%60;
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

int VideoHandler::reFormatTime(QString time)
{
    QStringList parts = time.split(':');

    int seconds = 0;
    if (parts.size()==3){
        seconds = parts[1].toInt()*3600 + parts[1].toInt()*60 + parts[2].toInt();
    }
    else if (parts.size()==2){
        seconds = parts[0].toInt()*60 + parts[1].toInt();
    }
    return seconds;
}
