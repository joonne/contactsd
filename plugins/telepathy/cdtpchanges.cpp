/** This file is part of Contacts daemon
 **
 ** GNU Lesser General Public License Usage
 ** This file may be used under the terms of the GNU Lesser General Public License
 ** version 2.1 as published by the Free Software Foundation.
 **/

#include "cdtpchanges.h"

#include <QContactAvatar>
#include <QContactGlobalPresence>
#include <QContactName>
#include <QContactNickname>
#include <QContactOnlineAccount>
#include <QContactOriginMetadata>
#include <QContactPresence>

QList<QContactDetail::DetailType> cdtpChangedDetails(CDTpContact::Changes changes)
{
    QList<QContactDetail::DetailType> rv;

    if ((changes & CDTpContact::Information) == 0) {
        if (changes & CDTpContact::Alias) {
            rv.append(QContactNickname::Type);
            rv.append(QContactName::Type);
        }
        if (changes & CDTpContact::Presence) {
            rv.append(QContactPresence::Type);
            rv.append(QContactGlobalPresence::Type);
        }
        if (changes & CDTpContact::Capabilities) {
            rv.append(QContactOnlineAccount::Type);
            rv.append(QContactOriginMetadata::Type);
        }
        if (changes & CDTpContact::Avatar) {
            rv.append(QContactAvatar::Type);
        }
    }

    return rv;
}
