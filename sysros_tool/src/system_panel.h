#pragma once
#include <QWidget>
class QTreeView;
class QFileSystemModel;
class QPushButton;
class QLineEdit;
class QModelIndex;

/**
 * @brief 系统文件管理页签：支持快速跳转家目录/根目录以及内置文本编辑。
 */
class SystemPanel : public QWidget {
    Q_OBJECT
public:
    explicit SystemPanel(QWidget* parent = nullptr);
private slots:
    void goHome();
    void goRoot();
    void openSelected();
    void handleDoubleClick(const QModelIndex& index);
private:
    QFileSystemModel* model_{};
    QTreeView* tree_{};
    QPushButton* homeBtn_{};
    QPushButton* rootBtn_{};
    QPushButton* openBtn_{};
};
