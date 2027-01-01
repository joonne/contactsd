/** This file is part of Contacts daemon
 **
 ** GNU Lesser General Public License Usage
 ** This file may be used under the terms of the GNU Lesser General Public License
 ** version 2.1 as published by the Free Software Foundation.
 **/

#ifndef CDTPROSTERCACHE_H
#define CDTPROSTERCACHE_H

#include <QDataStream>

// The version of the roster cache's format. A new version synchronises the
// contacts in full once: 2, as names now follow aliases; 3, as a rename now
// stores the display label; 4, as avatars are now copied for readers of
// contacts.
static const int CDTpRosterCacheVersion = 4;

// The roster cache a stream holds; none if written in another version.
template<typename Cache>
Cache cdtpReadRosterCache(QDataStream &stream)
{
    int version = 0;
    stream >> version;
    Cache cache;
    if (version == CDTpRosterCacheVersion) {
        stream >> cache;
    }
    return cache;
}

#endif // CDTPROSTERCACHE_H
