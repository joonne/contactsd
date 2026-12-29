#include "cdtpaliasname.h"
#include "cdtpchanges.h"

// The extensions' definitions, as the plugin links them.
#include <qcontactoriginmetadata_impl.h>

#include <QContactName>
#include <QtTest>

QTCONTACTS_USE_NAMESPACE

class TestAliasName : public QObject
{
    Q_OBJECT

private slots:
    void aContactWithoutANameFollowsItsAlias()
    {
        QVERIFY(cdtpNameFollowsAlias(QContactName(), QStringLiteral("id1"), QString(), QStringLiteral("Ada")));
    }

    void aNameOfItsOwnStays()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("Grandma"));

        QVERIFY(!cdtpNameFollowsAlias(name, QStringLiteral("id1"), QStringLiteral("Ada Lovelace"), QStringLiteral("Ada")));
    }

    // contactsd names a new contact from its alias, keeping the alias as the
    // name's custom label.
    void aNameTakenFromThePreviousAliasFollows()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("Ada"));
        name.setLastName(QStringLiteral("Lovelace"));
        name.setValue(QContactName::FieldCustomLabel, QStringLiteral("Ada Lovelace"));

        QVERIFY(cdtpNameFollowsAlias(name, QStringLiteral("id1"), QStringLiteral("Ada Lovelace"), QStringLiteral("Ada")));
    }

    // Without a change of alias, as when contactsd starts, a name it took
    // from the alias needs no change.
    void aNameAlreadyTakenFromTheAliasStays()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("Ada"));
        name.setValue(QContactName::FieldCustomLabel, QStringLiteral("Ada"));

        QVERIFY(!cdtpNameFollowsAlias(name, QStringLiteral("id1"), QStringLiteral("Ada"), QStringLiteral("Ada")));
    }

    // Until a contact is named, Telepathy gives their ID as their alias: a
    // name taken from it is no name of theirs.
    void aNameTakenFromTheContactsIdFollows()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("id1"));
        name.setValue(QContactName::FieldCustomLabel, QStringLiteral("id1"));

        QVERIFY(cdtpNameFollowsAlias(name, QStringLiteral("id1"), QStringLiteral("Deleted Account"),
                                     QStringLiteral("Deleted Account")));
    }

    // The name follows the alias, so a change of alias stores it too.
    void aChangeOfAliasStoresTheName()
    {
        QVERIFY(cdtpChangedDetails(CDTpContact::Alias).contains(QContactName::Type));
    }
};

QTEST_GUILESS_MAIN(TestAliasName)
#include "test-aliasname.moc"
