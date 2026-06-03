#include "libraryitem.h"
#include <QUuid>
#include <QDateTime>

QString LibraryItem::generateId() {
    return QString::number(QDateTime::currentMSecsSinceEpoch()) + "_" +
           QUuid::createUuid().toString(QUuid::Id128).left(8);
}

QJsonObject LibraryItem::toJson() const {
    QJsonObject obj;
    obj["id"] = id;
    obj["name"] = name;
    obj["type"] = type;
    obj["path"] = path;
    obj["size"] = size;
    obj["timestamp"] = timestamp;

    if (!children.isEmpty()) {
        QJsonArray arr;
        for (const auto& child : children) {
            arr.append(child->toJson());
        }
        obj["children"] = arr;
    }

    return obj;
}

std::shared_ptr<LibraryItem> LibraryItem::fromJson(const QJsonObject& obj) {
    auto item = std::make_shared<LibraryItem>();
    item->id = obj["id"].toString();
    item->name = obj["name"].toString();
    item->type = obj["type"].toString();
    item->path = obj["path"].toString();
    item->size = obj["size"].toInteger();
    item->timestamp = obj["timestamp"].toInteger();

    if (obj.contains("children")) {
        QJsonArray arr = obj["children"].toArray();
        for (const auto& childVal : arr) {
            auto child = LibraryItem::fromJson(childVal.toObject());
            if (child) {
                item->children.append(child);
            }
        }
    }

    return item;
}
