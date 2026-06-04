#include "presetmanager.h"
#include <QSettings>

PresetManager::PresetManager()
{
    initPresets();
}

void PresetManager::initPresets()
{
    QSettings settings("QuickSearch", "QuickSearch");

    int size = settings.beginReadArray("Presets");
    if (size > 0) {
        for (int i = 0; i < size && i < 50; ++i) {
            settings.setArrayIndex(i);
            PresetItem item;
            item.label = settings.value("label").toString().left(200);
            item.query = settings.value("query").toString().left(500);
            if (!item.label.isEmpty() && !item.query.isEmpty()) {
                m_presets.append(item);
            }
        }
    } else {
        m_presets = {
            {"找最近PDF",     "filetype:pdf after:2025"},
            {"特定网站内容",   "site:zhihu.com 人工智能"},
            {"学术论文",       "intitle:论文 filetype:pdf after:2024"},
            {"排除广告词",     "iPhone 评测 -购物 -买"},
        };
        saveToSettings();
    }
    settings.endArray();
}

QList<PresetItem> PresetManager::presets() const
{
    return m_presets;
}

bool PresetManager::addPreset(const QString &label, const QString &query)
{
    if (m_presets.size() >= 50) {
        return false;
    }
    m_presets.append({label, query});
    saveToSettings();
    return true;
}

void PresetManager::removePreset(int index)
{
    if (index >= 0 && index < m_presets.size()) {
        m_presets.removeAt(index);
        saveToSettings();
    }
}

void PresetManager::saveToSettings() const
{
    QSettings settings("QuickSearch", "QuickSearch");
    settings.remove("Presets");
    settings.beginWriteArray("Presets");
    for (int i = 0; i < m_presets.size(); ++i) {
        settings.setArrayIndex(i);
        settings.setValue("label", m_presets[i].label);
        settings.setValue("query", m_presets[i].query);
    }
    settings.endArray();
}