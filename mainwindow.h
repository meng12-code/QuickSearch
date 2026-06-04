#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>
#include "searchengine.h"
#include "presetmanager.h"

class QVBoxLayout;
class QAction;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSearchClicked();
    void onPresetClicked(const QString &preset);
    void onCopyLinkClicked();
    void onSettingsClicked();
    void onViewHistoryClicked();
    void onClearHistoryClicked();

private:
    void setupUI();
    void setupMenuBar();
    void setupTitle(QVBoxLayout *layout);
    void setupEngineSelector(QVBoxLayout *layout);
    void setupQueryInput(QVBoxLayout *layout);
    void setupPresetButtons(QVBoxLayout *layout);
    void setupActionButtons(QVBoxLayout *layout);

    QComboBox *engineCombo;
    QLineEdit *queryEdit;
    QPushButton *searchBtn;
    QPushButton *copyBtn;

    QAction *settingsAction;
    QAction *viewHistoryAction;
    QAction *clearHistoryAction;

    SearchEngine m_searchEngine;
    PresetManager m_presetManager;
    QStringList m_searchHistory;
};

#endif // MAINWINDOW_H