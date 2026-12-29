/** This file is part of Contacts daemon
 **
 ** GNU Lesser General Public License Usage
 ** This file may be used under the terms of the GNU Lesser General Public License
 ** version 2.1 as published by the Free Software Foundation.
 **/

#include "cdtpaliasname.h"

bool cdtpNameFollowsAlias(const QContactName &name, const QString &id, const QString &previousAlias, const QString &alias)
{
    const QString label(name.value<QString>(QContactName::FieldCustomLabel));
    return label != alias
        && (name.isEmpty() || (!previousAlias.isEmpty() && label == previousAlias)
            || (!id.isEmpty() && label == id));
}
