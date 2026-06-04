#include "mainwindow.h"
#include "settingsdialog.h"
#include "flowlayout.h"

#include <QApplication>
#include <QClipboard>
#include <QDesktopServices>
#include <QDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>
#include <QSettings>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    setupMenuBar();

    QSettings settings("QuickSearch", "QuickSearch");
    QStringList rawHistory = settings.value("History/searchHistory").toStringList();
    for (const QString &entry : rawHistory) {
        QString trimmed = entry.trimmed().left(500);
        if (!trimmed.isEmpty()) {
            m_searchHistory.append(trimmed);
        }
    }

    setWindowTitle("QuickSearch - 一键高级搜索");
    resize(520, 420);
}

MainWindow::~MainWindow() {}

void MainWindow::setupMenuBar()
{
    QMenu *settingsMenu = menuBar()->addMenu("设置");
    settingsAction = settingsMenu->addAction("偏好设置");
    connect(settingsAction, &QAction::triggered, this, &MainWindow::onSettingsClicked);

    QMenu *historyMenu = menuBar()->addMenu("查询历史");
    viewHistoryAction = historyMenu->addAction("查看历史");
    connect(viewHistoryAction, &QAction::triggered, this, &MainWindow::onViewHistoryClicked);

    clearHistoryAction = historyMenu->addAction("清除历史");
    connect(clearHistoryAction, &QAction::triggered, this, &MainWindow::onClearHistoryClicked);
}

void MainWindow::setupUI()
{
    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    setupTitle(mainLayout);
    setupEngineSelector(mainLayout);
    setupQueryInput(mainLayout);
    setupPresetButtons(mainLayout);
    setupActionButtons(mainLayout);

    mainLayout->addStretch();
    setCentralWidget(central);
}

void MainWindow::setupTitle(QVBoxLayout *layout)
{
    QLabel *title = new QLabel("🚀 QuickSearch - 高级搜索加速器");
    title->setStyleSheet("font-size: 18px; font-weight: bold; color: #2c3e50;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);
}

void MainWindow::setupEngineSelector(QVBoxLayout *layout)
{
    QHBoxLayout *engineLayout = new QHBoxLayout();
    QLabel *engineLabel = new QLabel("搜索引擎：");

    engineCombo = new QComboBox(this);
    engineCombo->addItems(m_searchEngine.names());
    engineCombo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    engineLayout->addWidget(engineLabel);
    engineLayout->addWidget(engineCombo);
    engineLayout->addStretch();
    layout->addLayout(engineLayout);
}

void MainWindow::setupQueryInput(QVBoxLayout *layout)
{
    queryEdit = new QLineEdit(this);
    queryEdit->setPlaceholderText("输入搜索词（支持 site: filetype: after: 等高级语法）");
    queryEdit->setStyleSheet("font-size: 14px; padding: 8px;");
    layout->addWidget(queryEdit);
}

void MainWindow::setupPresetButtons(QVBoxLayout *layout)
{
    FlowLayout *presetLayout = new FlowLayout(0, 6, 6);
    for (const auto &p : m_presetManager.presets()) {
        QPushButton *btn = new QPushButton(p.label);
        connect(btn, &QPushButton::clicked, this, [this, q = p.query]() { onPresetClicked(q); });
        presetLayout->addWidget(btn);
    }
    layout->addLayout(presetLayout);
}

void MainWindow::setupActionButtons(QVBoxLayout *layout)
{
    QHBoxLayout *btnLayout = new QHBoxLayout();

    searchBtn = new QPushButton("🔍 一键打开浏览器搜索", this);
    copyBtn = new QPushButton("📋 复制搜索链接", this);

    searchBtn->setStyleSheet("background-color: #3498db; color: white; font-size: 15px; padding: 10px;");
    copyBtn->setStyleSheet("background-color: #2ecc71; color: white; font-size: 15px; padding: 10px;");

    connect(searchBtn, &QPushButton::clicked, this, &MainWindow::onSearchClicked);
    connect(copyBtn, &QPushButton::clicked, this, &MainWindow::onCopyLinkClicked);

    btnLayout->addWidget(searchBtn);
    btnLayout->addWidget(copyBtn);
    layout->addLayout(btnLayout);
}

void MainWindow::onPresetClicked(const QString &preset)
{
    queryEdit->setText(preset);
}

void MainWindow::onSearchClicked()
{
    QString query = queryEdit->text().trimmed();
    if (query.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入搜索内容！");
        return;
    }

    m_searchHistory.prepend(query);
    if (m_searchHistory.size() > 100) {
        m_searchHistory = m_searchHistory.mid(0, 100);
    }

    QSettings settings("QuickSearch", "QuickSearch");
    settings.setValue("History/searchHistory", m_searchHistory);

    QString url = m_searchEngine.buildUrl(engineCombo->currentText(), query);
    QDesktopServices::openUrl(QUrl(url));
}

void MainWindow::onCopyLinkClicked()
{
    QString query = queryEdit->text().trimmed();
    if (query.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入搜索内容！");
        return;
    }

    QString url = m_searchEngine.buildUrl(engineCombo->currentText(), query);
    QApplication::clipboard()->setText(url);
    QMessageBox::information(this, "成功", "搜索链接已复制到剪贴板！");
}

void MainWindow::onSettingsClicked()
{
    SettingsDialog dlg(&m_searchEngine, &m_presetManager, this);
    dlg.exec();
    engineCombo->clear();
    engineCombo->addItems(m_searchEngine.names());
}

void MainWindow::onViewHistoryClicked()
{
    if (m_searchHistory.isEmpty()) {
        QMessageBox::information(this, "查询历史", "暂无历史记录。");
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle("查询历史");
    dlg.resize(400, 300);

    QVBoxLayout *layout = new QVBoxLayout(&dlg);
    QListWidget *list = new QListWidget();
    list->addItems(m_searchHistory);
    layout->addWidget(list);

    connect(list, &QListWidget::itemDoubleClicked, this, [this, &dlg](QListWidgetItem *item) {
        queryEdit->setText(item->text());
        dlg.accept();
    });

    QPushButton *closeBtn = new QPushButton("关闭");
    layout->addWidget(closeBtn);
    connect(closeBtn, &QPushButton::clicked, &dlg, &QDialog::accept);

    dlg.exec();
}

void MainWindow::onClearHistoryClicked()
{
    if (m_searchHistory.isEmpty()) {
        QMessageBox::information(this, "查询历史", "暂无历史记录可清除。");
        return;
    }

    int ret = QMessageBox::question(this, "清除历史", "确定要清除所有查询历史吗？",
                                    QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        m_searchHistory.clear();

        QSettings settings("QuickSearch", "QuickSearch");
        settings.remove("History/searchHistory");

        QMessageBox::information(this, "成功", "查询历史已清除！");
    }
}