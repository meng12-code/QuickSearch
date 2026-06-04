#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include <QString>
#include <QStringList>
#include <QMap>

class SearchEngine
{
public:
    SearchEngine();

    QStringList names() const;
    QString buildUrl(const QString &name, const QString &query) const;
    QString defaultEngine() const;

    bool addEngine(const QString &name, const QString &baseUrl);
    void removeEngine(const QString &name);

private:
    QMap<QString, QString> m_engines;
    void initEngines();
    void saveToSettings() const;
};

#endif // SEARCHENGINE_H