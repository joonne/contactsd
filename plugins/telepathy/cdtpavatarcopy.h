/** This file is part of Contacts daemon
 **
 ** GNU Lesser General Public License Usage
 ** This file may be used under the terms of the GNU Lesser General Public License
 ** version 2.1 as published by the Free Software Foundation.
 **/

#ifndef CDTPAVATARCOPY_H
#define CDTPAVATARCOPY_H

#include <QString>

// A copy of the avatar file source in dir, for whoever reads the contact
// (Telepathy's avatar cache is private to it); its path.
QString cdtpAvatarCopy(const QString &source, const QString &dir);

#endif
