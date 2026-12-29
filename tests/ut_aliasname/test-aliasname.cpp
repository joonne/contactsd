#include "cdtpaliasname.h"

#include <QContactName>
#include <QtTest>

QTCONTACTS_USE_NAMESPACE

class TestAliasName : public QObject
{
    Q_OBJECT

private slots:
    void aContactWithoutANameFollowsItsAlias()
    {
        QVERIFY(cdtpNameFollowsAlias(QContactName(), QString(), QStringLiteral("Ada")));
    }

    void aNameOfItsOwnStays()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("Grandma"));

        QVERIFY(!cdtpNameFollowsAlias(name, QStringLiteral("Ada Lovelace"), QStringLiteral("Ada")));
    }

    // contactsd names a new contact from its alias, keeping the alias as the
    // name's custom label.
    void aNameTakenFromThePreviousAliasFollows()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("Ada"));
        name.setLastName(QStringLiteral("Lovelace"));
        name.setValue(QContactName::FieldCustomLabel, QStringLiteral("Ada Lovelace"));

        QVERIFY(cdtpNameFollowsAlias(name, QStringLiteral("Ada Lovelace"), QStringLiteral("Ada")));
    }

    // Without a change of alias, as when contactsd starts, a name it took
    // from the alias needs no change.
    void aNameAlreadyTakenFromTheAliasStays()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("Ada"));
        name.setValue(QContactName::FieldCustomLabel, QStringLiteral("Ada"));

        QVERIFY(!cdtpNameFollowsAlias(name, QStringLiteral("Ada"), QStringLiteral("Ada")));
    }
};

QTEST_GUILESS_MAIN(TestAliasName)
#include "test-aliasname.moc"
