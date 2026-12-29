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
        QVERIFY(cdtpNameFollowsAlias(QContactName(), QString()));
    }

    void aNameOfItsOwnStays()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("Grandma"));

        QVERIFY(!cdtpNameFollowsAlias(name, QStringLiteral("Ada Lovelace")));
    }

    // contactsd names a new contact from its alias, keeping the alias as the
    // name's custom label.
    void aNameTakenFromThePreviousAliasFollows()
    {
        QContactName name;
        name.setFirstName(QStringLiteral("Ada"));
        name.setLastName(QStringLiteral("Lovelace"));
        name.setValue(QContactName::FieldCustomLabel, QStringLiteral("Ada Lovelace"));

        QVERIFY(cdtpNameFollowsAlias(name, QStringLiteral("Ada Lovelace")));
    }
};

QTEST_GUILESS_MAIN(TestAliasName)
#include "test-aliasname.moc"
