#include<QPlainTextEdit>
#include<QMenuBar>
#include<QMenu>
#include<QAction>
#include<QFile>
#include<QTextStream>
#include<QStatusBar>
#include<QLabel>

#include"MainWindow.h"
#include"dialogs/FileDirDialog.h"
#include"dialogs/ErrorDialog.h"

MainWindow::MainWindow()
{
    currentFilePath = "null";
    this->resize(800, 600);
    MainEditArea = new QPlainTextEdit;

    this->setCentralWidget(MainEditArea);

    setupMenuBar();
    this->setMenuBar(MenuBar);
    
    setupStatusBar();
    this->setStatusBar(statusBar);
}

void MainWindow::setupMenuBar()
{
    MenuBar = new QMenuBar;

    auto* fileMenu = MenuBar->addMenu("文件");
    auto* openFileAction = fileMenu->addAction("打开或新建文件");
    auto* saveFileAction = fileMenu->addAction("保存文件");
    connect(openFileAction, &QAction::triggered, this, &MainWindow::openFile);
    connect(saveFileAction, &QAction::triggered, this, &MainWindow::saveFile);

    auto* editMenu = MenuBar->addMenu("编辑");
    auto* undoEditAction = editMenu->addAction("撤销");
}

void MainWindow::setupStatusBar()
{
    statusBar = new QStatusBar;

    auto* fileStatus = new QLabel("正在编辑:" + currentFilePath);
    statusBar->addWidget(fileStatus);

    connect(this, &MainWindow::fileOpened, statusBar, [this, fileStatus]()
{
    fileStatus->setText("正在编辑:" + currentFilePath);
});

    connect(this, &MainWindow::fileSaved, statusBar, [this]()
{
    statusBar->showMessage("文件已保存", 3000);
});
}

void MainWindow::openFile()
{
    FileDirDialog dlg;
    if(dlg.exec() == QDialog::Accepted)
    {
        currentFilePath = dlg.path();
        QFile currentFile(currentFilePath);
        if(!currentFile.open(QIODeviceBase::ExistingOnly | QIODeviceBase::ReadOnly))
        {
            ErrorDialog dlg(CREATE_FAILED);
            dlg.exec();
            return;
        }
        fileOpened();
        
        MainEditArea->clear();
        if(currentFile.size())
        {
            QTextStream in(&currentFile);

            while(!in.atEnd())
            {
                QString line = in.readLine();
                MainEditArea->appendPlainText(line);
            }
        }
    }
}

void MainWindow::saveFile()
{
    QFile target(currentFilePath);
    if(target.open(QIODeviceBase::WriteOnly | QIODeviceBase::Text))
    {
        QTextStream out(&target);
        out << MainEditArea->toPlainText();
    }
    target.close();
    fileSaved();
}