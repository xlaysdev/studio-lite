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
#include <QLabel>
#include <QPushButton>
#include <QProcess>
#include <QCoreApplication>
#include <QDir>
#include <QUuid>
#include <QFileInfo>
#include <QProcessEnvironment>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QDialogButtonBox>
#include <QFile>
#include <QUrl>
#include <QRegularExpression>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCloseEvent>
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
 setWindowTitle("Roblox Studio Lite[*]");setWindowModified(false);resize(1120,720);
 setStyleSheet("QMainWindow,QWidget{background:#202329;color:#d9dee7;} QTreeWidget,QTableWidget,QPlainTextEdit{background:#171a1f;border:1px solid #343a44;} QHeaderView::section{background:#292e36;padding:5px;border:0;} QMenuBar,QMenu,QToolBar{background:#252a31;} QMenu::item:selected{background:#3a4657;} QTabBar::tab{background:#292e36;padding:7px;} QTabBar::tab:selected{background:#3b4655;}");
 auto file=menuBar()->addMenu("&File");file->addAction("&Open Place…",this,&MainWindow::openDialog,QKeySequence::Open);file->addAction("&Save",this,&MainWindow::save,QKeySequence::Save);file->addAction("Save &As",this,&MainWindow::saveAs,QKeySequence::SaveAs);file->addAction("Publish to Roblox Open Cloud…",this,&MainWindow::publishDialog);file->addSeparator();file->addAction("Exit",this,&QWidget::close);
 auto view=menuBar()->addMenu("&View");view->addAction("Reset layout",[this]{auto a=findChild<QDockWidget*>("Explorer");auto b=findChild<QDockWidget*>("Properties");if(a&&b)resizeDocks({a,b},{260,280},Qt::Horizontal);});
 explorer=new QTreeWidget;explorer->setHeaderLabel("Explorer");explorer->setUniformRowHeights(true);dock("Explorer",explorer,Qt::LeftDockWidgetArea);
 properties=new QTableWidget(0,2);properties->setHorizontalHeaderLabels({"Property","Value"});properties->horizontalHeader()->setStretchLastSection(true);properties->verticalHeader()->setVisible(false);properties->setEditTriggers(QAbstractItemView::DoubleClicked|QAbstractItemView::EditKeyPressed);dock("Properties",properties,Qt::RightDockWidgetArea);
 auto assets=new QListWidget;assets->addItems({"Asset browser — local files only","Asset insertion not implemented yet"});dock("Assets",assets,Qt::BottomDockWidgetArea);
 viewport=new SceneView;setCentralWidget(viewport);scripts=new QTabWidget;scripts->setTabsClosable(true);scripts->setMovable(true);dock("Scripts",scripts,Qt::BottomDockWidgetArea);
 connect(explorer,&QTreeWidget::itemSelectionChanged,this,&MainWindow::selectionChanged);connect(properties,&QTableWidget::cellChanged,this,&MainWindow::propertyChanged);
 addScriptTab("Script.lua","-- Script editor foundation. Project script source loading is next milestone.\n");statusBar()->showMessage("Ready — open an .rbxlx project");
}
void MainWindow::addScriptTab(const QString &name,const QString &text){auto e=new QPlainTextEdit;e->setLineWrapMode(QPlainTextEdit::NoWrap);e->setFont(QFont("Consolas",10));new LuauHighlighter(e->document());e->setPlainText(text);scripts->addTab(e,name);}
void MainWindow::openDialog(){QString p=QFileDialog::getOpenFileName(this,"Open Roblox place",{},"Roblox place files (*.rbxl *.rbxlx);;Binary place (*.rbxl);;XML place (*.rbxlx);;All files (*.*)");if(!p.isEmpty())openProject(p);}
void MainWindow::openProject(const QString &p){
    if(isWindowModified()){QMessageBox box(QMessageBox::Warning,"Unsaved changes","The current place has unsaved edits. Save them before opening another file?",QMessageBox::Save|QMessageBox::Discard|QMessageBox::Cancel,this);box.setDefaultButton(QMessageBox::Save);const auto choice=box.exec();if(choice==QMessageBox::Cancel)return;if(choice==QMessageBox::Save){save();if(isWindowModified())return;}}
    QString loadPath=p;
    openedBinaryPlace=false;
    if(p.endsWith(".rbxl",Qt::CaseInsensitive)){
        QString converter=qEnvironmentVariable("STUDIO_LITE_RBXL_CONVERTER");
#ifdef Q_OS_WIN
        if(converter.isEmpty())converter=QCoreApplication::applicationDirPath()+"/rbxl-convert.exe";
#else
        if(converter.isEmpty())converter=QCoreApplication::applicationDirPath()+"/rbxl-convert";
#endif
        const QString converted=QDir::tempPath()+"/StudioLite_"+QUuid::createUuid().toString(QUuid::WithoutBraces)+".rbxlx";
        QProcess decoder;decoder.start(converter,{QFileInfo(p).absoluteFilePath(),converted});
        if(!decoder.waitForStarted(5000)||!decoder.waitForFinished(120000)||decoder.exitStatus()!=QProcess::NormalExit||decoder.exitCode()!=0){
            const QString details=decoder.readAllStandardError()+decoder.readAllStandardOutput();
            QMessageBox::critical(this,"RBXL decode failed",QString("Studio Lite couldn't run its rbx-dom decoder.\n\nExpected converter: %1\n\nBuild tools/rbxl-convert with Rust/Cargo, or set STUDIO_LITE_RBXL_CONVERTER to its path.\n\n%2").arg(converter,QString::fromUtf8(details)));
            QFile::remove(converted);return;
        }
        if(!QFileInfo::exists(converted)){QMessageBox::critical(this,"RBXL decode failed","The decoder finished but did not create an RBXLX output file.");return;}
        loadPath=converted;
        openedBinaryPlace=true;
    }
    QString err;if(!project.load(loadPath,&err)){QMessageBox::critical(this,"Open failed",err);openedBinaryPlace=false;return;}
    rebuildExplorer();setWindowModified(false);
    statusBar()->showMessage(openedBinaryPlace?"Decoded and loaded binary place — use Save As to export RBXLX":"Loaded "+p);
}
void MainWindow::save(){if(openedBinaryPlace||project.path().isEmpty()){saveAs();return;}QString err;if(!project.save(project.path(),&err))QMessageBox::critical(this,"Save failed",err);else {setWindowModified(false);statusBar()->showMessage("Saved "+project.path());}}
void MainWindow::saveAs(){QString p=QFileDialog::getSaveFileName(this,"Save project",project.path(),"Roblox XML (*.rbxlx)");if(p.isEmpty())return;if(!p.endsWith(".rbxlx",Qt::CaseInsensitive))p+=".rbxlx";QString err;if(!project.save(p,&err))QMessageBox::critical(this,"Save failed",err);else {openedBinaryPlace=false;setWindowModified(false);statusBar()->showMessage("Saved "+p);}}

void MainWindow::publishDialog(){
    if(project.path().isEmpty()||!project.path().endsWith(".rbxlx",Qt::CaseInsensitive)){
        QMessageBox::warning(this,"Publish","Open or save an RBXLX place file first. Binary RBXL files are not supported by this editor yet.");return;
    }
    QDialog d(this);d.setWindowTitle("Publish place via Roblox Open Cloud");d.setMinimumWidth(440);
    auto form=new QFormLayout(&d);
    auto universe=new QLineEdit;universe->setPlaceholderText("Experience / Universe ID (digits)");
    auto place=new QLineEdit;place->setPlaceholderText("Place ID (digits)");
    auto key=new QLineEdit;key->setEchoMode(QLineEdit::Password);key->setPlaceholderText("Paste API key — session only, never saved");
    form->addRow("Universe ID:",universe);form->addRow("Place ID:",place);form->addRow("Open Cloud API key:",key);
    auto note=new QLabel("Uploads the currently opened .rbxlx file to the existing place. Publishing replaces the live place version. Use a key scoped only to this experience with the required publish permission.");
    note->setWordWrap(true);form->addRow(note);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);buttons->button(QDialogButtonBox::Ok)->setText("Continue to publish");
    form->addRow(buttons);connect(buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);connect(buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    if(d.exec()!=QDialog::Accepted)return;
    const QString uid=universe->text().trimmed(),pid=place->text().trimmed(),apiKey=key->text().trimmed();
    if(!QRegularExpression("^[0-9]{1,20}$").match(uid).hasMatch()||!QRegularExpression("^[0-9]{1,20}$").match(pid).hasMatch()||apiKey.isEmpty()){
        QMessageBox::warning(this,"Publish","Enter numeric Universe and Place IDs and a non-empty API key.");return;
    }
    if(QMessageBox::warning(this,"Confirm live publish","This sends the opened place file to Roblox and publishes a new live version. This cannot be undone from Studio Lite. Continue?",QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
    QFile source(project.path());if(!source.open(QIODevice::ReadOnly)){QMessageBox::critical(this,"Publish","Could not read the current RBXLX file.");return;}
    const QByteArray payload=source.readAll();source.close();
    QUrl url(QString("https://apis.roblox.com/universes/v1/%1/places/%2/versions?versionType=Published").arg(uid,pid));
    QNetworkRequest req(url);req.setHeader(QNetworkRequest::ContentTypeHeader,"application/xml");req.setRawHeader("x-api-key",apiKey.toUtf8());
    auto manager=new QNetworkAccessManager(this);statusBar()->showMessage("Publishing place to Roblox Open Cloud…");
    auto reply=manager->post(req,payload);
    connect(reply,&QNetworkReply::finished,this,[this,reply,manager](){
        const QByteArray body=reply->readAll();const auto code=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const auto json=QJsonDocument::fromJson(body);const auto obj=json.object();
        if(reply->error()==QNetworkReply::NoError&&code>=200&&code<300&&obj.contains("versionNumber")){
            QMessageBox::information(this,"Publish successful",QString("Roblox accepted the publish. Place version: %1").arg(obj.value("versionNumber").toVariant().toString()));
            statusBar()->showMessage("Published successfully — version "+obj.value("versionNumber").toVariant().toString());
        }else{
            QString detail=obj.value("message").toString();if(detail.isEmpty())detail=obj.value("error").toObject().value("message").toString();
            if(detail.isEmpty())detail=reply->errorString();
            QMessageBox::critical(this,"Publish failed",QString("HTTP %1\n%2\nCheck the API key permissions, Universe ID, Place ID, and Creator Dashboard.").arg(code).arg(detail));
            statusBar()->showMessage("Roblox publish failed");
        }
        reply->deleteLater();manager->deleteLater();
    });
}

void MainWindow::addItemTree(QTreeWidgetItem *parent,const QDomElement &e){if(e.tagName()!="Item")return;auto item=new QTreeWidgetItem(parent,{project.itemName(e)+" ["+e.attribute("class")+"]"});item->setData(0,Qt::UserRole,project.itemId(e));for(QDomElement c=e.firstChildElement("Item");!c.isNull();c=c.nextSiblingElement("Item"))addItemTree(item,c);}
void MainWindow::rebuildExplorer(){explorer->clear();QDomNodeList items=project.dom().elementsByTagName("Item");QSet<QString> nested;for(int i=0;i<items.size();++i){QDomElement e=items.at(i).toElement();if(e.parentNode().toElement().tagName()=="Item")nested.insert(project.itemId(e));}for(int i=0;i<items.size();++i){QDomElement e=items.at(i).toElement();if(!nested.contains(project.itemId(e)))addItemTree(nullptr,e);}explorer->expandToDepth(1);}
void MainWindow::selectionChanged(){auto selected=explorer->selectedItems();properties->blockSignals(true);properties->setRowCount(0);selectedId.clear();if(selected.isEmpty()){properties->blockSignals(false);return;}selectedId=selected.first()->data(0,Qt::UserRole).toString();auto item=project.findItemById(selectedId);QDomElement props=item.firstChildElement("Properties");for(QDomElement e=props.firstChildElement();!e.isNull();e=e.nextSiblingElement()){int r=properties->rowCount();properties->insertRow(r);properties->setItem(r,0,new QTableWidgetItem(e.attribute("name")));properties->setItem(r,1,new QTableWidgetItem(e.text()));}properties->blockSignals(false);}
void MainWindow::propertyChanged(int row,int col){if(col!=1||selectedId.isEmpty())return;auto item=project.findItemById(selectedId);if(item.isNull())return;project.setPropertyText(item,properties->item(row,0)->text(),properties->item(row,1)->text());setWindowModified(true);};
void MainWindow::closeEvent(QCloseEvent *event){if(!isWindowModified()){event->accept();return;}QMessageBox box(QMessageBox::Warning,"Unsaved changes","Save changes before closing?",QMessageBox::Save|QMessageBox::Discard|QMessageBox::Cancel,this);box.setDefaultButton(QMessageBox::Save);const auto choice=box.exec();if(choice==QMessageBox::Cancel){event->ignore();return;}if(choice==QMessageBox::Save){save();if(isWindowModified()){event->ignore();return;}}event->accept();}
