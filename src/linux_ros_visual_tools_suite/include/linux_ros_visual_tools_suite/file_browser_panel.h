#pragma once
#include "module_base.h"
#include <QFileSystemModel>
#include <QTreeView>
#include <QPushButton>

class FileBrowserPanel : public ModuleBase {
    Q_OBJECT
public:
    explicit FileBrowserPanel(QWidget* parent = nullptr);
private slots:
    void goHome();
    void goRoot();
private:
    QFileSystemModel* model_{};
    QTreeView* tree_{};
    QPushButton* homeBtn_{};
    QPushButton* rootBtn_{};
};
