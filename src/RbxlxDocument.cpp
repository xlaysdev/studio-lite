#include "RbxlxDocument.h"
#include <QFile>
#include <QSaveFile>
bool RbxlxDocument::load(const QString &path, QString *error) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) { if(error)*error=f.errorString(); return false; }
    QDomDocument parsed;
    QString msg; int line=0,col=0;
    if (!parsed.setContent(&f, true, &msg, &line, &col)) {
        if(error)*error=QString("%1 (line %2, column %3)").arg(msg).arg(line).arg(col);
        return false;
    }
    if (parsed.documentElement().tagName() != "roblox") {
        if(error)*error="This is not a recognizable RBXLX XML document.";
        return false;
    }
    doc=parsed; currentPath=path; return true;
}
bool RbxlxDocument::save(const QString &path, QString *error) {
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly)) { if(error)*error=f.errorString(); return false; }
    QByteArray data=doc.toByteArray(2);
    if(f.write(data)!=data.size()) { if(error)*error=f.errorString(); f.cancelWriting(); return false; }
    if(!f.commit()) { if(error)*error=f.errorString(); return false; }
    currentPath=path;
    return true;
}
QString RbxlxDocument::itemId(const QDomElement &item) const { return item.attribute("referent"); }
QDomElement RbxlxDocument::findItemById(const QString &id) const {
    QDomNodeList all=doc.elementsByTagName("Item");
    for(int i=0;i<all.size();++i) { QDomElement e=all.at(i).toElement(); if(e.attribute("referent")==id) return e; }
    return {};
}
QString RbxlxDocument::itemName(const QDomElement &item) const {
    for(QDomElement p=item.firstChildElement("Properties");!p.isNull();p=p.nextSiblingElement("Properties"))
        for(QDomElement v=p.firstChildElement("string");!v.isNull();v=v.nextSiblingElement("string"))
            if(v.attribute("name")=="Name") return v.text();
    return item.attribute("class","Item");
}
void RbxlxDocument::setPropertyText(QDomElement item,const QString &property,const QString &value) {
    QDomElement props=item.firstChildElement("Properties");
    if(props.isNull()) { props=doc.createElement("Properties"); item.appendChild(props); }
    QDomNodeList nodes=props.childNodes();
    for(int i=0;i<nodes.size();++i) { QDomElement e=nodes.at(i).toElement(); if(e.attribute("name")==property) { if(e.firstChild().isNull())e.appendChild(doc.createTextNode(value));else e.firstChild().setNodeValue(value);return; } }
    QDomElement e=doc.createElement("string"); e.setAttribute("name",property); e.appendChild(doc.createTextNode(value)); props.appendChild(e);
}
