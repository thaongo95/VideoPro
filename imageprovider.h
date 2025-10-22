#pragma once
#include <QQuickImageProvider>
#include <QImage>
#include <QMutex>

class VideoImageProvider : public QQuickImageProvider {
public:
    VideoImageProvider();

    QImage requestImage(const QString &id, QSize *size, const QSize &requestedSize) override;
    void setFrame(const QImage &frame);

private:
    QImage m_frame;
    QMutex m_mutex;
};
