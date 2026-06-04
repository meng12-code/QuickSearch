#include "settingsdialog.h"
#include "searchengine.h"
#include "presetmanager.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>

SettingsDialog::SettingsDialog(SearchEngine *engine, PresetManager *preset,
                               QWidget *parent)
    : QDialog(parent), m_engine(engine), m_preset(preset)
{
    setupUI();
    setWindowTitle("设置");
    resize(480, 400);
}

void SettingsDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    tabWidget = new QTabWidget(this);

    QWidget *engineTab = new QWidget();
    QVBoxLayout *engineTabLayout = new QVBoxLayout(engineTab);

    engineList = new QListWidget();
    engineTabLayout->addWidget(new QLabel("搜索引擎列表："));
    engineTabLayout->addWidget(engineList);

    QHBoxLayout *engineAddLayout = new QHBoxLayout();
    engineNameEdit = new QLineEdit();
    engineNameEdit->setPlaceholderText("引擎名称");
    engineUrlEdit = new QLineEdit();
    engineUrlEdit->setPlaceholderText("搜索URL（搜索词用 %s 或 ?q=）");
    QPushButton *addEngineBtn = new QPushButton("添加");
    QPushButton *removeEngineBtn = new QPushButton("删除选中");
    engineAddLayout->addWidget(engineNameEdit);
    engineAddLayout->addWidget(engineUrlEdit);
    engineAddLayout->addWidget(addEngineBtn);
    engineAddLayout->addWidget(removeEngineBtn);
    engineTabLayout->addLayout(engineAddLayout);

    connect(addEngineBtn, &QPushButton::clicked, this, &SettingsDialog::onAddEngine);
    connect(removeEngineBtn, &QPushButton::clicked, this, &SettingsDialog::onRemoveEngine);

    QWidget *presetTab = new QWidget();
    QVBoxLayout *presetTabLayout = new QVBoxLayout(presetTab);

    presetList = new QListWidget();
    presetTabLayout->addWidget(new QLabel("预设搜索列表："));
    presetTabLayout->addWidget(presetList);

    QHBoxLayout *presetAddLayout = new QHBoxLayout();
    presetLabelEdit = new QLineEdit();
    presetLabelEdit->setPlaceholderText("按钮标签");
    presetQueryEdit = new QLineEdit();
    presetQueryEdit->setPlaceholderText("搜索语法");
    QPushButton *addPresetBtn = new QPushButton("添加");
    QPushButton *removePresetBtn = new QPushButton("删除选中");
    presetAddLayout->addWidget(presetLabelEdit);
    presetAddLayout->addWidget(presetQueryEdit);
    presetAddLayout->addWidget(addPresetBtn);
    presetAddLayout->addWidget(removePresetBtn);
    presetTabLayout->addLayout(presetAddLayout);

    connect(addPresetBtn, &QPushButton::clicked, this, &SettingsDialog::onAddPreset);
    connect(removePresetBtn, &QPushButton::clicked, this, &SettingsDialog::onRemovePreset);

    tabWidget->addTab(engineTab, "搜索引擎");
    tabWidget->addTab(presetTab, "预设搜索");
    mainLayout->addWidget(tabWidget);

    refreshEngineList();
    refreshPresetList();
}

void SettingsDialog::refreshEngineList()
{
    engineList->clear();
    for (const auto &name : m_engine->names()) {
        engineList->addItem(name);
    }
}

void SettingsDialog::refreshPresetList()
{
    presetList->clear();
    for (const auto &p : m_preset->presets()) {
        presetList->addItem(p.label + "  →  " + p.query);
    }
}

void SettingsDialog::onAddEngine()
{
    QString name = engineNameEdit->text().trimmed();
    QString url = engineUrlEdit->text().trimmed();
    if (name.isEmpty() || url.isEmpty()) {
        QMessageBox::warning(this, "提示", "引擎名称和URL不能为空！");
        return;
    }
    if (!m_engine->addEngine(name, url)) {
        QMessageBox::warning(this, "提示", "URL 无效，只支持 http/https 协议！");
        return;
    }
    engineNameEdit->clear();
    engineUrlEdit->clear();
    refreshEngineList();
}

void SettingsDialog::onRemoveEngine()
{
    int row = engineList->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要删除的引擎！");
        return;
    }
    QString name = engineList->currentItem()->text();
    m_engine->removeEngine(name);
    refreshEngineList();
}

void SettingsDialog::onAddPreset()
{
    QString label = presetLabelEdit->text().trimmed();
    QString query = presetQueryEdit->text().trimmed();
    if (label.isEmpty() || query.isEmpty()) {
        QMessageBox::warning(this, "提示", "标签和搜索词不能为空！");
        return;
    }
    if (!m_preset->addPreset(label, query)) {
        QMessageBox::warning(this, "提示", "预设数量已达上限（50个）！");
        return;
    }
    presetLabelEdit->clear();
    presetQueryEdit->clear();
    refreshPresetList();
}

void SettingsDialog::onRemovePreset()
{
    int row = presetList->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要删除的预设！");
        return;
    }
    m_preset->removePreset(row);
    refreshPresetList();
}