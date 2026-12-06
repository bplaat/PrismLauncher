#include <QTemporaryDir>
#include <QTest>

#include "minecraft/auth/AccountList.h"

class AccountListTest : public QObject {
    Q_OBJECT

   private slots:
    void offlineAccountIsPlayable()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        const auto path = directory.filePath("accounts.json");

        AccountList accounts;
        accounts.setListFilePath(path);
        QVERIFY(!accounts.hasPlayableAccount());

        const auto account = MinecraftAccount::createOffline("OfflinePlayer");
        account->login()->start();
        accounts.addAccount(account);
        accounts.setDefaultAccount(account);
        QVERIFY(accounts.hasPlayableAccount());
        QVERIFY(accounts.saveList());

        AccountList reloaded;
        reloaded.setListFilePath(path);
        QVERIFY(reloaded.loadList());
        QVERIFY(reloaded.hasPlayableAccount());
        const auto defaultAccount = reloaded.defaultAccount();
        QVERIFY(defaultAccount);
        QVERIFY(!defaultAccount->ownsMinecraft());
        QCOMPARE(defaultAccount->profileName(), QString("OfflinePlayer"));
    }

    void microsoftAccountWithoutEntitlementIsNotPlayable()
    {
        AccountList accounts;
        accounts.addAccount(MinecraftAccount::createBlankMSA());
        QVERIFY(!accounts.hasPlayableAccount());
    }
};

QTEST_GUILESS_MAIN(AccountListTest)
#include "AccountList_test.moc"
