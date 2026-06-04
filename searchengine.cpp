#include "searchengine.h"
#include <QUrl>
#include <QSettings>

SearchEngine::SearchEngine()
{
    initEngines();
}

void SearchEngine::initEngines()
{
    QSettings settings("QuickSearch", "QuickSearch");

    int size = settings.beginReadArray("Engines");
    if (size > 0) {
        for (int i = 0; i < size; ++i) {
            settings.setArrayIndex(i);
            QString name = settings.value("name").toString().left(100);
            QString url = settings.value("url").toString().left(2000);
            if (!name.isEmpty() && !url.isEmpty()) {
                m_engines.insert(name, url);
            }
        }
    } else {
        m_engines = {
            {"Google",      "https://www.google.com/search?q="},
            {"Bing / Edge", "https://www.bing.com/search?q="},
        };
        saveToSettings();
    }
    settings.endArray();
}

QStringList SearchEngine::names() const
{
    return m_engines.keys();
}

QString SearchEngine::buildUrl(const QString &name, const QString &query) const
{
    QString baseUrl = m_engines.value(name, m_engines.value(defaultEngine()));
    return baseUrl + QUrl::toPercentEncoding(query);
}

QString SearchEngine::defaultEngine() const
{
    return "Google";
}

bool SearchEngine::addEngine(const QString &name, const QString &baseUrl)
{
    QUrl parsed(baseUrl);
    if (!parsed.isValid() || !(parsed.scheme() == "https" || parsed.scheme() == "http")) {
        return false;
    }
    m_engines.insert(name, baseUrl);
    saveToSettings();
    return true;
}

void SearchEngine::removeEngine(const QString &name)
{
    m_engines.remove(name);
    saveToSettings();
}

void SearchEngine::saveToSettings() const
{
    QSettings settings("QuickSearch", "QuickSearch");
    settings.remove("Engines");
    settings.beginWriteArray("Engines");
    int i = 0;
    for (auto it = m_engines.constBegin(); it != m_engines.constEnd(); ++it, ++i) {
        settings.setArrayIndex(i);
        settings.setValue("name", it.key());
        settings.setValue("url", it.value());
    }
    settings.endArray();
}