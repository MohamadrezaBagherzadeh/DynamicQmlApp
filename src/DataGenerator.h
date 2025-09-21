#ifndef DATAGENERATOR_H
#define DATAGENERATOR_H

#include <QObject>
#include <QTimer>
#include <random>

class DataGenerator : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int value READ value NOTIFY valueChanged)
    Q_PROPERTY(QString id READ id CONSTANT)

public:
    explicit DataGenerator(const QString& id, int msec, int minv, int maxv, QObject* parent = nullptr);

    int value() const { return m_value; }
    QString id() const { return m_id; }

public slots:
    void start();
    void stop();

signals:
    void valueChanged(int newValue);

private slots:
    void onTimeout();

private:
    QTimer m_timer;
    int m_value = 0;
    int m_min, m_max;
    QString m_id;
    std::mt19937 m_rng;
    std::uniform_int_distribution<int> m_dist;
};

#endif // DATAGENERATOR_H
