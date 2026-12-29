/** This file is part of Contacts daemon
 **
 ** GNU Lesser General Public License Usage
 ** This file may be used under the terms of the GNU Lesser General Public License
 ** version 2.1 as published by the Free Software Foundation.
 **/

#ifndef CDTPCHANGES_H
#define CDTPCHANGES_H

#include <QContactDetail>
#include <QList>

#include "cdtpcontact.h"

QTCONTACTS_USE_NAMESPACE

// The details a contact's changes touch, to store only those; none for all.
QList<QContactDetail::DetailType> cdtpChangedDetails(CDTpContact::Changes changes);

// The changes to store for a contact, of those requested and those made.
CDTpContact::Changes cdtpChangesToStore(CDTpContact::Changes requested, CDTpContact::Changes made);

#endif // CDTPCHANGES_H
