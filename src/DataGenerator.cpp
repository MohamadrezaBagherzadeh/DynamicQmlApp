#include "DataGenerator.h"

#include <QDebug>
#include <chrono>

DataGenerator::DataGenerator(const QString& id, int msec, int minv, int maxv, QObject* parent)
    : QObject(parent),
    m_min(minv),
    m_max(maxv),
    m_id(id),
    m_rng(static_cast<unsigned>(std::chrono::high_resolution_clock::now().time_since_epoch().count())),
    m_dist(m_min, m_max)
{
    m_timer.setInterval(msec);
    connect(&m_timer, &QTimer::timeout, this, &DataGenerator::onTimeout);
}

void DataGenerator::start()
{
    if (!m_timer.isActive())
        m_timer.start();
}

void DataGenerator::stop()
{
    if (m_timer.isActive())
        m_timer.stop();
}

void DataGenerator::onTimeout()
{
    int v = m_dist(m_rng);
    m_value = v;
    qDebug().nospace() << m_id << " value changed to " << v;
    emit valueChanged(v);
}
