#include "linux_ros_visual_tools_suite/file_browser_panel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDir>

FileBrowserPanel::FileBrowserPanel(QWidget* parent)
    : ModuleBase(tr("文件浏览"), parent) {
    auto* v = qobject_cast<QVBoxLayout*>(layout());
    auto* h = new QHBoxLayout();
    homeBtn_ = new QPushButton(tr("家目录"), this);
    rootBtn_ = new QPushButton(tr("根目录"), this);
    h->addWidget(homeBtn_);
    h->addWidget(rootBtn_);
    h->addStretch();

    model_ = new QFileSystemModel(this);
    model_->setRootPath("/");
    tree_ = new QTreeView(this);
    tree_->setModel(model_);
    tree_->setRootIndex(model_->index(QDir::homePath()));

    v->addLayout(h);
    v->addWidget(tree_);

    connect(homeBtn_, &QPushButton::clicked, this, &FileBrowserPanel::goHome);
    connect(rootBtn_, &QPushButton::clicked, this, &FileBrowserPanel::goRoot);
}

void FileBrowserPanel::goHome(){
    tree_->setRootIndex(model_->index(QDir::homePath()));
}

void FileBrowserPanel::goRoot(){
    tree_->setRootIndex(model_->index("/"));
}
