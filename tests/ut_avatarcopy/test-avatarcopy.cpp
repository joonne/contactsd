#include "cdtpavatarcopy.h"

#include <QTemporaryDir>
#include <QtTest>

class TestAvatarCopy : public QObject
{
    Q_OBJECT

    static QString writeFile(const QString &path, const QByteArray &data)
    {
        QFile file(path);
        file.open(QIODevice::WriteOnly);
        file.write(data);
        return path;
    }

    static QByteArray readFile(const QString &path)
    {
        QFile file(path);
        file.open(QIODevice::ReadOnly);
        return file.readAll();
    }

private slots:
    void theCopyHoldsTheAvatar()
    {
        QTemporaryDir cache, avatars;
        const QString source = writeFile(cache.path() + QStringLiteral("/token"), "picture");

        QCOMPARE(readFile(cdtpAvatarCopy(source, avatars.path())), QByteArray("picture"));
    }

    void anotherAvatarHasACopyOfItsOwn()
    {
        QTemporaryDir cache, avatars;
        cdtpAvatarCopy(writeFile(cache.path() + QStringLiteral("/token1"), "picture"), avatars.path());
        const QString other = writeFile(cache.path() + QStringLiteral("/token2"), "another picture");

        QCOMPARE(readFile(cdtpAvatarCopy(other, avatars.path())), QByteArray("another picture"));
    }

    void anAvatarThatCantBeReadHasNoCopy()
    {
        QTemporaryDir cache, avatars;

        QCOMPARE(cdtpAvatarCopy(cache.path() + QStringLiteral("/missing"), avatars.path()), QString());
    }

    void theFolderIsMadeForTheFirstCopy()
    {
        QTemporaryDir cache, data;
        const QString source = writeFile(cache.path() + QStringLiteral("/token"), "picture");

        QCOMPARE(readFile(cdtpAvatarCopy(source, data.path() + QStringLiteral("/data/avatars"))),
                 QByteArray("picture"));
    }
};

QTEST_GUILESS_MAIN(TestAvatarCopy)
#include "test-avatarcopy.moc"
