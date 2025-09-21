#include "BackendManager.h"

BackendManager::BackendManager(QObject* parent) : QObject(parent) {}

void BackendManager::loadBackendConfig(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open config file:" << filePath;
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        qWarning() << "Config is not a JSON array";
        return;
    }

    QJsonArray arr = doc.array();
    for (auto val : arr) {
        QJsonObject obj = val.toObject();
        QString id = obj.value("id").toString();
        int msec = obj.value("msec").toInt();
        int min = obj.value("min").toInt();
        int max = obj.value("max").toInt();

        DataGenerator* gen = new DataGenerator(id, msec, min, max, this);
        gen->start();
        m_generators.append(gen);

        emit generatorAdded(gen);
    }
}

void BackendManager::loadFrontendConfig(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open config file:" << filePath;
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        qWarning() << "Config is not a JSON array";
        return;
    }

    m_array_front = doc.array();
}

QList<QObject *> BackendManager::generators() const
{
    QList<QObject*> list;
    for (auto g : m_generators)
        list.append(g);
    return list;
}

QVariantMap BackendManager::getFrontConfigById(const QString& id)
{
    for (const QJsonValue &val : m_array_front)
    {
        QJsonObject obj = val.toObject();
        if (obj["dataSource"].toString() == id) {
            return obj.toVariantMap();
        }
    }
    return {};
}
