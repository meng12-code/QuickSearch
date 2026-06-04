#ifndef PRESETMANAGER_H
#define PRESETMANAGER_H

#include <QString>
#include <QList>

struct PresetItem
{
    QString label;
    QString query;
};

class PresetManager
{
public:
    PresetManager();

    QList<PresetItem> presets() const;

    bool addPreset(const QString &label, const QString &query);
    void removePreset(int index);

private:
    QList<PresetItem> m_presets;
    void initPresets();
    void saveToSettings() const;
};

#endif // PRESETMANAGER_H