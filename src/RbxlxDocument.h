#pragma once
#include <QDomDocument>
#include <QString>
#include <QDomElement>
class RbxlxDocument {
public:
    bool load(const QString &path, QString *error = nullptr);
    bool save(const QString &path, QString *error = nullptr) const;
    QDomDocument &dom() { return doc; }
    const QDomDocument &dom() const { return doc; }
    QString path() const { return currentPath; }
    QDomElement root() const { return doc.documentElement(); }
    QDomElement findItemById(const QString &id) const;
    QString itemId(const QDomElement &item) const;
    QString itemName(const QDomElement &item) const;
    void setPropertyText(const QDomElement &item, const QString &property, const QString &value);
private:
    QDomDocument doc;
    QString currentPath;
};
