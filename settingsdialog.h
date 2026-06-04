#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>

class SearchEngine;
class PresetManager;
class QListWidget;
class QLineEdit;
class QTabWidget;

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    SettingsDialog(SearchEngine *engine, PresetManager *preset,
                   QWidget *parent = nullptr);

private slots:
    void onAddEngine();
    void onRemoveEngine();
    void onAddPreset();
    void onRemovePreset();

private:
    void setupUI();
    void refreshEngineList();
    void refreshPresetList();

    SearchEngine *m_engine;
    PresetManager *m_preset;

    QTabWidget *tabWidget;
    QListWidget *engineList;
    QLineEdit *engineNameEdit;
    QLineEdit *engineUrlEdit;
    QListWidget *presetList;
    QLineEdit *presetLabelEdit;
    QLineEdit *presetQueryEdit;
};

#endif // SETTINGSDIALOG_H