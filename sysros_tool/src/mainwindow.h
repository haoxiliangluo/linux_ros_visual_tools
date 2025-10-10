#pragma once
#include <QMainWindow>

class QTabWidget;
class SystemPanel;
class ProcessPanel;
class ResourcePanel;
class RosPanel;

/**
 * @brief 应用主窗口，采用 Tab 形式组织各功能面板。
 */
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
};
