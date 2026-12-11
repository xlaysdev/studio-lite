#pragma once
#include <QMainWindow>
#include <QTreeWidget>
#include <QTableWidget>
#include <QTabWidget>
#include <QPlainTextEdit>
#include <QDockWidget>
#include "RbxlxDocument.h"
class SceneView;
class MainWindow:public QMainWindow{
    Q_OBJECT
public: explicit MainWindow(QWidget *parent=nullptr); void openProject(const QString &path);
protected: void closeEvent(QCloseEvent *event) override;
private slots: void openDialog(); void save(); void saveAs(); void publishDialog(); void selectionChanged(); void propertyChanged(int row,int col);
private:
    void rebuildExplorer(); void addItemTree(QTreeWidgetItem *parent,const QDomElement &item);
    void buildUi(); void addScriptTab(const QString &name,const QString &text);
    QDockWidget *dock(const QString &title,QWidget *widget,Qt::DockWidgetArea area);
    RbxlxDocument project; QTreeWidget *explorer=nullptr; QTableWidget *properties=nullptr;
    QTabWidget *scripts=nullptr; SceneView *viewport=nullptr; QString selectedId; bool openedBinaryPlace=false;
};
