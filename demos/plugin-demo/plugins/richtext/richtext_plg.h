#pragma once

/**
 * \file richtext_plg.h
 * \brief Definition of the RichTextPlugin class
 * \author Diego Iastrubni (diegoiast@gmail.com)
 *  License LGPL
 * \see RichTextPlugin
 */

#include "iplugin.h"

class QAction;

class RichTextPlugin : public IPlugin {
    Q_OBJECT
  public:
    RichTextPlugin();
    ~RichTextPlugin();

    virtual void showAbout() override;
    QWidget *getConfigDialog();
    virtual QStringList myExtensions() override;
    virtual int canOpenFile(const QString &fileName) override;
    virtual bool canCloseClient(CloseReason) override;
    virtual qmdiClient *openFile(const QString &fileName, int line = -1, int column = -1,
                                 int extra = -1) override;

  public slots:
    void fileNew();

  private:
    QAction *actionNew;
    QActionGroup *_newFileActions;

    bool makeBackups;
    bool showLineNumbers;
    bool makeCurrentLine;
    bool wordWrap;
    QFont editorFont;
    int endOfLine;
};
