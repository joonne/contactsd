/** This file is part of Contacts daemon
 **
 ** GNU Lesser General Public License Usage
 ** This file may be used under the terms of the GNU Lesser General Public License
 ** version 2.1 as published by the Free Software Foundation.
 **/

#include "cdtpchanges.h"

#include <QContactAvatar>
#include <QContactGlobalPresence>
#include <QContactOnlineAccount>
#include <QContactOriginMetadata>
#include <QContactPresence>

QList<QContactDetail::DetailType> cdtpChangedDetails(CDTpContact::Changes changes)
{
    QList<QContactDetail::DetailType> rv;

    // A change of alias renames the contact, and so changes its display
    // label: the whole contact is stored.
    if ((changes & (CDTpContact::Information | CDTpContact::Alias)) == 0) {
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

CDTpContact::Changes cdtpChangesToStore(CDTpContact::Changes requested, CDTpContact::Changes made)
{
    // A contact without a cached record is stored whole.
    if ((requested & CDTpContact::Added) == CDTpContact::Added)
        return CDTpContact::All;
    return made;
}
