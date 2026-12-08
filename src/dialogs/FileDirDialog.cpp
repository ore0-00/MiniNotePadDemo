#include"FileDirDialog.h"
#include"ErrorDialog.h"
#include<QLineEdit>
#include<QPushButton>
#include<QDir>

FileDirDialog::FileDirDialog()
{
    subWidgets = new QHBoxLayout(this);

    auto* edit = new QLineEdit;
    auto* acceptButton = new QPushButton("确定");

    subWidgets->addWidget(edit);
    subWidgets->addWidget(acceptButton);

    connect(acceptButton, &QPushButton::clicked, this, [this, edit]()
{
    accept(edit->text());
});
}

void FileDirDialog::accept(QString currentPath)
{
    currentPath = currentPath.trimmed();
    const QFileInfo path(currentPath);

    if(currentPath.isEmpty() || !path.isAbsolute() || path.suffix().compare("txt", Qt::CaseInsensitive) != 0)
    {
        ErrorDialog dlg(ILLEGAL_DIR);
        dlg.exec();
        return;
    }

    const QDir currentDir = path.absoluteDir();
    if(!currentDir.exists())
    {
        ErrorDialog dlg(ILLEGAL_PARENT_DIR);
        dlg.exec();
        return;
    }

    if(path.exists() && !path.isFile())
    {
        ErrorDialog dlg(PATH_IS_DIR);
        dlg.exec();
        return;
    }

    if(!path.exists())
    {
        auto* dlg = new ErrorDialog(CFM_CREATE);
        if(dlg->exec() == QDialog::Accepted)
        {
            QFile newFile(path.absoluteFilePath());
            newFile.open(QIODeviceBase::NewOnly | QIODeviceBase::WriteOnly);
            if(!newFile.isOpen())
            {
                ErrorDialog dlg(CREATE_FAILED);
                dlg.exec();
                return;
            }
            newFile.close();
        }
    }
    absolutePath = path.absoluteFilePath();
    QDialog::accept();
}