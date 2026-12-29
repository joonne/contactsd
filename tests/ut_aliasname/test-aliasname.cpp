#include "cdtpaliasname.h"
#include "cdtpchanges.h"
#include "cdtprostercache.h"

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

    void aRosterCacheOfAnotherVersionIsNotRead()
    {
        QByteArray data;
        QDataStream out(&data, QIODevice::WriteOnly);
        out << (CDTpRosterCacheVersion + 1) << QHash<QString, int>({ { QStringLiteral("id1"), 1 } });

        QDataStream in(data);
        QVERIFY((cdtpReadRosterCache<QHash<QString, int>>(in).isEmpty()));
    }

    void aRosterCacheOfThisVersionIsRead()
    {
        const QHash<QString, int> cache({ { QStringLiteral("id1"), 1 } });
        QByteArray data;
        QDataStream out(&data, QIODevice::WriteOnly);
        out << CDTpRosterCacheVersion << cache;

        QDataStream in(data);
        QCOMPARE((cdtpReadRosterCache<QHash<QString, int>>(in)), cache);
    }

    // Contacts stored before their names followed their aliases are
    // synchronised in full once, to name them.
    void aRosterCacheFromBeforeNamesFollowedAliasesIsNotRead()
    {
        QByteArray data;
        QDataStream out(&data, QIODevice::WriteOnly);
        out << 1 << QHash<QString, int>({ { QStringLiteral("id1"), 1 } });

        QDataStream in(data);
        QVERIFY((cdtpReadRosterCache<QHash<QString, int>>(in).isEmpty()));
    }
};

QTEST_GUILESS_MAIN(TestAliasName)
#include "test-aliasname.moc"
