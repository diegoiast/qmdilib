#pragma once
/**
 * \file editorplugin.h
 * \brief Definition of the EditorPlugin class
 * \author Diego Iastrubni (diegoiast@gmail.com)
 *  License LGPL
 * \see EditorPlugin
 */

#include "iplugin.h"

class QAction;

class EditorPlugin : public IPlugin {
    Q_OBJECT
  public:
    EditorPlugin();
    ~EditorPlugin();

    virtual void showAbout() override;
    virtual QStringList myExtensions() override;
    virtual int canOpenFile(const QString &fileName) override;
    virtual qmdiClient *openFile(const QString &fileName, int line = -1, int column = -1,
                                 int extra = -1) override;

  public slots:
    void fileNew();
    virtual void configurationHasBeenModified() override;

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
