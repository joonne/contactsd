/** This file is part of Contacts daemon
 **
 ** GNU Lesser General Public License Usage
 ** This file may be used under the terms of the GNU Lesser General Public License
 ** version 2.1 as published by the Free Software Foundation.
 **/

#ifndef CDTPALIASNAME_H
#define CDTPALIASNAME_H

#include <QContactName>
#include <QString>

QTCONTACTS_USE_NAMESPACE

// Whether a contact's name is to be taken from its alias, which was
// previousAlias: the name is the one taken from that alias, or from the
// contact's ID, which Telepathy gives as the alias of an unnamed contact, or
// the contact has none.
bool cdtpNameFollowsAlias(const QContactName &name, const QString &id, const QString &previousAlias,
                          const QString &alias);

#endif // CDTPALIASNAME_H
