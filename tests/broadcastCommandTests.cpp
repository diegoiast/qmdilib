#include <QtTest>
#include <iplugin.h>
#include <pluginmanager.h>

class FakePlugin : public IPlugin {
  public:
    FakePlugin(int priority) : priority(priority) {
        name = QString("Fake%1").arg(priority);
        autoEnabled = true;
    }
    int canHandleAsyncCommand(const QString &, const CommandArgs &) const override {
        return priority;
    }
    QFuture<CommandArgs> handleCommandAsync(const QString &command, const CommandArgs &) override {
        received.append(command);
        return {};
    }

    int priority;
    QStringList received;
};

class BroadcastCommandTests : public QObject {
    Q_OBJECT

  private slots:
    void init() {
        manager = new PluginManager;
        high = new FakePlugin(CommandPriority::HighPriority);
        low = new FakePlugin(CommandPriority::LowPriority);
        none = new FakePlugin(CommandPriority::CannotHandle);
        disabled = new FakePlugin(CommandPriority::HighestPriority);
        for (auto plugin : {high, low, none, disabled}) {
            manager->addPlugin(plugin);
        }
        disabled->setEnabled(false);
    }

    // Deletes also the plugins
    void cleanup() { delete manager; }

    void broadcastReachesEveryPluginWhichHandlesIt() {
        manager->broadcastCommand("Event", {});

        QCOMPARE(high->received, QStringList{"Event"});
        QCOMPARE(low->received, QStringList{"Event"});
        QVERIFY(none->received.isEmpty());
        QVERIFY(disabled->received.isEmpty());
    }

    void commandReachesOnlyTheBestPlugin() {
        manager->handleCommandAsync("Question", {});

        QCOMPARE(high->received, QStringList{"Question"});
        QVERIFY(low->received.isEmpty());
        QVERIFY(none->received.isEmpty());
        QVERIFY(disabled->received.isEmpty());
    }

  private:
    PluginManager *manager = nullptr;
    FakePlugin *high = nullptr;
    FakePlugin *low = nullptr;
    FakePlugin *none = nullptr;
    FakePlugin *disabled = nullptr;
};

QTEST_MAIN(BroadcastCommandTests)
#include "broadcastCommandTests.moc"
