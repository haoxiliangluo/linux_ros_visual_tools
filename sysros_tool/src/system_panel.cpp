#include "system_panel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileSystemModel>
#include <QTreeView>
#include <QPushButton>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QDir>
#include <QFont>
#include <QFileInfo>
#include <QFile>
#include <QTextStream>
#include <QDialog>
#include <QTextEdit>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QSize>

SystemPanel::SystemPanel(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    auto* btns = new QHBoxLayout();

    // --- 顶部快捷按钮 ----------------------------------------------------------
    homeBtn_ = new QPushButton(tr("家目录"), this);
    rootBtn_ = new QPushButton(tr("根目录"), this);
    openBtn_ = new QPushButton(tr("打开/编辑"), this);
    btns->addWidget(homeBtn_);
    btns->addWidget(rootBtn_);
    btns->addWidget(openBtn_);
    btns->addStretch();

    // QFileSystemModel 能够懒加载目录内容，适合大型文件树。
    model_ = new QFileSystemModel(this);
    model_->setRootPath("/");

    // --- 文件树视图 ------------------------------------------------------------
    tree_ = new QTreeView(this);
    tree_->setModel(model_);
    tree_->setRootIndex(model_->index(QDir::homePath()));
    tree_->setSortingEnabled(true);
    tree_->setSelectionMode(QAbstractItemView::SingleSelection);
    tree_->setSelectionBehavior(QAbstractItemView::SelectRows);
    tree_->setAlternatingRowColors(true);
    tree_->setIconSize(QSize(24, 24));
    QFont treeFont = tree_->font();
    treeFont.setPointSizeF(treeFont.pointSizeF() * 1.2);
    tree_->setFont(treeFont);
    tree_->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    for (int col = 1; col < model_->columnCount(); ++col) {
        tree_->header()->setSectionResizeMode(col, QHeaderView::ResizeToContents);
    }

    layout->addLayout(btns);
    layout->addWidget(tree_);

    connect(homeBtn_, &QPushButton::clicked, this, &SystemPanel::goHome);
    connect(rootBtn_, &QPushButton::clicked, this, &SystemPanel::goRoot);
    connect(openBtn_, &QPushButton::clicked, this, &SystemPanel::openSelected);
    connect(tree_, &QTreeView::doubleClicked, this, &SystemPanel::handleDoubleClick);
}

void SystemPanel::goHome() {
    // 切换到当前用户家目录。
    tree_->setRootIndex(model_->index(QDir::homePath()));
}

void SystemPanel::goRoot() {
    // 浏览根目录时采用绝对路径。
    tree_->setRootIndex(model_->index("/"));
}

void SystemPanel::handleDoubleClick(const QModelIndex& index) {
    if (index.isValid()) {
        tree_->setCurrentIndex(index);
        openSelected();
    }
}

void SystemPanel::openSelected() {
    const QModelIndex index = tree_->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, tr("提示"), tr("请先选择一个文件项。"));
        return;
    }

    const QString path = model_->filePath(index);
    QFileInfo info(path);
    if (!info.exists()) {
        QMessageBox::warning(this, tr("错误"), tr("目标不存在: %1").arg(path));
        return;
    }

    if (info.isDir()) {
        tree_->setRootIndex(index);
        return;
    }

    // --- 文本文件编辑对话框 --------------------------------------------------
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("无法打开"), tr("读取文件失败: %1").arg(file.errorString()));
        return;
    }
    const QString originalContent = QString::fromUtf8(file.readAll());
    file.close();

    QDialog dialog(this);
    dialog.setWindowTitle(tr("编辑: %1").arg(info.fileName()));
    dialog.resize(800, 600);

    auto* dialogLayout = new QVBoxLayout(&dialog);
    auto* editor = new QTextEdit(&dialog);
    editor->setPlainText(originalContent);
    QFont editFont = editor->font();
    editFont.setPointSizeF(editFont.pointSizeF() * 1.1);
    editor->setFont(editFont);
    dialogLayout->addWidget(editor);

    auto* buttonBox = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    dialogLayout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QFile outFile(path);
        if (!outFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            QMessageBox::warning(this, tr("保存失败"), tr("写入文件失败: %1").arg(outFile.errorString()));
            return;
        }
        // 重写文件内容，默认以 UTF-8 编码输出。
        QTextStream stream(&outFile);
        stream.setCodec("UTF-8");
        stream << editor->toPlainText();
        outFile.close();
        QMessageBox::information(this, tr("完成"), tr("已保存文件: %1").arg(path));
    }
}
