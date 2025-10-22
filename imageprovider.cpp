#include "imageprovider.h"

VideoImageProvider::VideoImageProvider()
    : QQuickImageProvider(QQuickImageProvider::Image)
{}

QImage VideoImageProvider::requestImage(const QString &, QSize *size, const QSize &) {
    QMutexLocker locker(&m_mutex);
    if (size)
        *size = m_frame.size();
    return m_frame.isNull() ? QImage(640, 480, QImage::Format_RGB32) : m_frame;
}

void VideoImageProvider::setFrame(const QImage &frame) {
    QMutexLocker locker(&m_mutex);
    m_frame = frame;
}
