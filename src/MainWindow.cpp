#include "MainWindow.h"
#include "SceneView.h"
#include <QMenuBar>
#include <QToolBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QTextEdit>
#include <QSyntaxHighlighter>
#include <QRegularExpression>
#include <QTextCharFormat>
#include <QListWidget>
#include <QStatusBar>
#include <QFont>
class LuauHighlighter:public QSyntaxHighlighter{
public:using QSyntaxHighlighter::QSyntaxHighlighter;
protected:void highlightBlock(const QString &s)override{
    QTextCharFormat kw;kw.setForeground(QColor("#70a9ff"));
    static QRegularExpression re("\\b(local|function|end|if|then|else|elseif|for|while|do|return|true|false|nil|and|or|not|in)\\b");
    auto i=re.globalMatch(s);while(i.hasNext()){auto m=i.next();setFormat(m.capturedStart(),m.capturedLength(),kw);}
    QTextCharFormat str;str.setForeground(QColor("#a8d88d"));
    QRegularExpression sr("\"[^\"\\\\]*(?:\\\\.[^\"\\\\]*)*\"|'[^'\\\\]*(?:\\\\.[^'\\\\]*)*'");
    auto j=sr.globalMatch(s);while(j.hasNext()){auto m=j.next();setFormat(m.capturedStart(),m.capturedLength(),str);}
    QTextCharFormat comment;comment.setForeground(QColor("#7f8995"));int c=s.indexOf("--");if(c>=0)setFormat(c,s.size()-c,comment);
}};
MainWindow::MainWindow(QWidget *p):QMainWindow(p){buildUi();}
QDockWidget *MainWindow::dock(const QString &t,QWidget *w,Qt::DockWidgetArea a){auto d=new QDockWidget(t,this);d->setWidget(w);d->setObjectName(t);d->setFeatures(QDockWidget::DockWidgetMovable|QDockWidget::DockWidgetFloatable|QDockWidget::DockWidgetClosable);addDockWidget(a,d);return d;}
void MainWindow::buildUi(){
 setWindowTitle("Roblox Studio Lite");resize(1120,720);
 setStyleSheet("QMainWindow,QWidget{background:#202329;color:#d9dee7;} QTreeWidget,QTableWidget,QPlainTextEdit{background:#171a1f;border:1px solid #343a44;} QHeaderView::section{background:#292e36;padding:5px;border:0;} QMenuBar,QMenu,QToolBar{background:#252a31;} QMenu::item:selected{background:#3a4657;} QTabBar::tab{background:#292e36;padding:7px;} QTabBar::tab:selected{background:#3b4655;}");
 auto file=menuBar()->addMenu("&File");file->addAction("&Open RBXLX",this,&MainWindow::openDialog,QKeySequence::Open);file->addAction("Save &As",this,&MainWindow::saveAs,QKeySequence::SaveAs);file->addSeparator();file->addAction("Exit",this,&QWidget::close);
 auto view=menuBar()->addMenu("&View");view->addAction("Reset layout",[this]{auto a=findChild<QDockWidget*>("Explorer");auto b=findChild<QDockWidget*>("Properties");if(a&&b)resizeDocks({a,b},{260,280},Qt::Horizontal);});
 explorer=new QTreeWidget;explorer->setHeaderLabel("Explorer");explorer->setUniformRowHeights(true);dock("Explorer",explorer,Qt::LeftDockWidgetArea);
 properties=new QTableWidget(0,2);properties->setHorizontalHeaderLabels({"Property","Value"});properties->horizontalHeader()->setStretchLastSection(true);properties->verticalHeader()->setVisible(false);properties->setEditTriggers(QAbstractItemView::DoubleClicked|QAbstractItemView::EditKeyPressed);dock("Properties",properties,Qt::RightDockWidgetArea);
 auto assets=new QListWidget;assets->addItems({"Asset browser — local files only","Asset insertion not implemented yet"});dock("Assets",assets,Qt::BottomDockWidgetArea);
 viewport=new SceneView;setCentralWidget(viewport);scripts=new QTabWidget;scripts->setTabsClosable(true);scripts->setMovable(true);dock("Scripts",scripts,Qt::BottomDockWidgetArea);
 connect(explorer,&QTreeWidget::itemSelectionChanged,this,&MainWindow::selectionChanged);connect(properties,&QTableWidget::cellChanged,this,&MainWindow::propertyChanged);
 addScriptTab("Script.lua","-- Script editor foundation. Project script source loading is next milestone.\n");statusBar()->showMessage("Ready — open an .rbxlx project");
}
void MainWindow::addScriptTab(const QString &name,const QString &text){auto e=new QPlainTextEdit;e->setLineWrapMode(QPlainTextEdit::NoWrap);e->setFont(QFont("Consolas",10));new LuauHighlighter(e->document());e->setPlainText(text);scripts->addTab(e,name);}
void MainWindow::openDialog(){QString p=QFileDialog::getOpenFileName(this,"Open Roblox XML project",{},"Roblox XML (*.rbxlx)");if(!p.isEmpty())openProject(p);}
void MainWindow::openProject(const QString &p){QString err;if(!project.load(p,&err)){QMessageBox::critical(this,"Open failed",err);return;}rebuildExplorer();statusBar()->showMessage("Loaded "+p);}
void MainWindow::saveAs(){if(project.path().isEmpty()){openDialog();return;}QString p=QFileDialog::getSaveFileName(this,"Save project",project.path(),"Roblox XML (*.rbxlx)");if(p.isEmpty())return;if(!p.endsWith(".rbxlx",Qt::CaseInsensitive))p+=".rbxlx";QString err;if(!project.save(p,&err))QMessageBox::critical(this,"Save failed",err);else statusBar()->showMessage("Saved "+p);}
void MainWindow::addItemTree(QTreeWidgetItem *parent,const QDomElement &e){if(e.tagName()!="Item")return;auto item=new QTreeWidgetItem(parent,{project.itemName(e)+" ["+e.attribute("class")+"]"});item->setData(0,Qt::UserRole,project.itemId(e));for(QDomElement c=e.firstChildElement("Item");!c.isNull();c=c.nextSiblingElement("Item"))addItemTree(item,c);}
void MainWindow::rebuildExplorer(){explorer->clear();QDomNodeList items=project.dom().elementsByTagName("Item");QSet<QString> nested;for(int i=0;i<items.size();++i){QDomElement e=items.at(i).toElement();if(e.parentNode().toElement().tagName()=="Item")nested.insert(project.itemId(e));}for(int i=0;i<items.size();++i){QDomElement e=items.at(i).toElement();if(!nested.contains(project.itemId(e)))addItemTree(nullptr,e);}explorer->expandToDepth(1);}
void MainWindow::selectionChanged(){auto selected=explorer->selectedItems();properties->blockSignals(true);properties->setRowCount(0);selectedId.clear();if(selected.isEmpty()){properties->blockSignals(false);return;}selectedId=selected.first()->data(0,Qt::UserRole).toString();auto item=project.findItemById(selectedId);QDomElement props=item.firstChildElement("Properties");for(QDomElement e=props.firstChildElement();!e.isNull();e=e.nextSiblingElement()){int r=properties->rowCount();properties->insertRow(r);properties->setItem(r,0,new QTableWidgetItem(e.attribute("name")));properties->setItem(r,1,new QTableWidgetItem(e.text()));}properties->blockSignals(false);}
void MainWindow::propertyChanged(int row,int col){if(col!=1||selectedId.isEmpty())return;auto item=project.findItemById(selectedId);if(item.isNull())return;project.setPropertyText(item,properties->item(row,0)->text(),properties->item(row,1)->text());}
