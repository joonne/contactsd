/** This file is part of Contacts daemon
 **
 ** GNU Lesser General Public License Usage
 ** This file may be used under the terms of the GNU Lesser General Public License
 ** version 2.1 as published by the Free Software Foundation.
 **/

#include "cdtpavatarcopy.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>

QString cdtpAvatarCopy(const QString &source, const QString &dir)
{
    QFile file(source);
    if (!file.open(QIODevice::ReadOnly))
        return QString();
    const QByteArray data = file.readAll();

    QDir().mkpath(dir);
    // Named by its contents, as the account's own avatar is.
    const QString copy = QDir(dir).filePath(QString::fromLatin1(
            QCryptographicHash::hash(data, QCryptographicHash::Md5).toHex()));
    QFile::copy(source, copy);
    return copy;
}
