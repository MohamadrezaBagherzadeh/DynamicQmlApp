#ifndef BACKENDMANAGER_H
#define BACKENDMANAGER_H

#include <QVector>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include "DataGenerator.h"

class BackendManager : public QObject
{
    Q_OBJECT
public:
    explicit BackendManager(QObject* parent = nullptr);

    Q_PROPERTY(QList<QObject*> generators READ generators NOTIFY generatorsChanged)
    Q_INVOKABLE QVariantMap getFrontConfigById(const QString& id);

    QList<QObject*> generators() const;

    void loadBackendConfig(const QString& filePath);
    void loadFrontendConfig(const QString &filePath);

signals:
    void generatorAdded(DataGenerator* generator);
    void generatorsChanged();

private:
    QVector<DataGenerator*> m_generators;

    QJsonArray m_array_front;

};

#endif // BACKENDMANAGER_H
