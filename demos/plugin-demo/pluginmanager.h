#pragma once

/**
 * \file pluginmanager.h
 * \brief Definition of the PluginManager class
 * \author Diego Iastrubni (diegoiast@gmail.com)
 *  License LGPL 2 or 3
 * \see PluginManager
 */

#include <QFuture>
#include <QMainWindow>

#include "qmdiglobalconfig.h"
#include "qmdihost.h"

class qmdiHost;
class qmdiServer;
class qmdiTabWidget;

class QPopupMenu;
class QSettings;
class IPlugin;
class ConfigDialog;
class PluginModel;

namespace Ui {
class PluginManagedWindow;
}

enum class Panels { West, East, South };

class PluginManager;

typedef QHash<QString, QVariant> CommandArgs;

class ClosedDocuments {
  public:
    ClosedDocuments(int maxSize = 10) : maxSize(maxSize) {}

    void push(const QString &docName);
    QString pop();
    void remove(const QString &doc);
    QList<QString> peekNext(int count = 5);
    void updateMenu(PluginManager *manager, QMenu *menu, int count = 5);
    void setAllDocuments(const QStringList &newList);
    inline bool hasDocuments() const { return !closedDocuments.isEmpty(); }
    inline const QStringList &getAllDocuments() const { return closedDocuments; }

  private:
    QStringList closedDocuments;
    int maxSize;
};

class PluginManager : public QMainWindow, public qmdiHost {
    Q_OBJECT
    friend class PluginModel;
    friend class ConfigDialog;

  public:
    PluginManager();
    virtual ~PluginManager();
    int tabForFileName(const QString &fileName) const;
    qmdiClient *clientForFileName(const QString &fileName) const;
    void setNativeSettingsManager(const QString &organization = {},
                                  const QString &application = {});
    virtual void closeEvent(QCloseEvent *event) override;

  public slots:
    void setFileSettingsManager(const QString &fileName);

    void removeBuiltinActions();
    void addBuiltinActions();
    void restoreSettings();
    void saveSettings();
    void updateActionsStatus();
    qmdiClient *openFile(const QString &fileName, int line = -1, int column = -1, int extra = -1);
    bool openFiles(const QStringList &fileNames);

    QFuture<CommandArgs> handleCommandAsync(const QString &command, const CommandArgs &args);
    void broadcastCommand(const QString &command, const CommandArgs &args);

  public:
    QDockWidget *createNewPanel(Panels p, const QString &name, const QString &title,
                                QWidget *widget);
    void hidePanels(Qt::DockWidgetArea area);
    void showPanels(Qt::DockWidgetArea area);
    qmdiClient *currentClient() const;
    void replaceMdiServer(qmdiServer *newServer);
    inline qmdiServer *getMdiServer() const { return mdiServer; }

    virtual void onClientClosed(qmdiClient *client) override;
    inline bool isInMinimizedMode() const { return actionHideGUI->isChecked(); }

    QList<IPlugin *> enabledPlugins() const;
    IPlugin *bestPluginForFile(const QString &fileName) const;

  public slots:
    void addPlugin(IPlugin *newplugin);
    IPlugin *findPlugin(const QString &name) const;
    void removePlugin(IPlugin *oldplugin);
    void enablePlugin(IPlugin *plugin);
    void disablePlugin(IPlugin *plugin);
    void closeClient();
    void focusCenter();
    void updateToolbarsMenu();
    qmdiActionGroup *getContextMenuActions(const QString &menuId, const QString &filePath);

    void on_actionOpen_triggered();
    void on_actionClose_triggered();
    void on_actionCloseAll_triggered();
    void on_actionCloseOthers_triggered();
    void on_actionConfigure_triggered();
    void on_actionQuit_triggered();
    void on_actionPrev_triggered();
    void on_actionNext_triggered();
    void on_actionHideGUI_changed();
    void doMoveTabForward();
    void doMoveTabBackward();

  public:
    int visibleTabs() const;
    qmdiClient *getMdiClient(int i) const;
    void loadConfig(const QString &fileName);

  signals:
    void configurationUpdated();
    void newFileRequested(QObject *sender);
    void newClientAdded(qmdiClient *);
    void minimizedModeChanged(bool isMinimized);

  public:
    QAction *actionNewFile;
    QAction *actionOpen;
    QAction *actionClose;
    QAction *actionCloseAll;
    QAction *actionCloseOthers;
    QAction *actionQuit;
    QAction *actionConfig;
    QAction *actionNextTab;
    QAction *actionPrevTab;
    QAction *actionMoveTabRight;
    QAction *actionMoveTabLeft;
    QList<QDockWidget *> getAllDockWidgets() const;
    QAction *actionHideGUI;

  protected:
    void initGUI();

    Ui::PluginManagedWindow *ui;
    QSettings *settingsManager;
    ClosedDocuments closedDocuments;
    QMenu *closedDocumentsMenu;
    QMenu *toolbarsMenu;
    QAction *showDocksAction;

    QList<IPlugin *> plugins;
    qmdiServer *mdiServer;
    qmdiGlobalConfig config;
};
