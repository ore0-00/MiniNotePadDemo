#include"ErrorDialog.h"
#include<QVBoxLayout>
#include<QLabel>
#include<QPushButton>

ErrorDialog::ErrorDialog(ERROR_CODE code)
{

    setWindowTitle("ERROR");
    auto* widgets = new QVBoxLayout(this);
    auto* acceptButton = new QPushButton("确定");
    
    auto* content = new QLabel;
    switch(code)
    {
        case ILLEGAL_DIR:
        content->setText("目录非法");
        break;

        case ILLEGAL_PARENT_DIR:
        content->setText("父目录不存在");
        break;

        case PATH_IS_DIR:
        content->setText("未明确目标文件");
        break;

        case CFM_CREATE:
        content->setText("目标文件不存在 点击'确定'将自动创建新文件");
        break;

        case CREATE_FAILED:
        content->setText("创建失败");
        break;
    }

    widgets->addWidget(content);
    widgets->addWidget(acceptButton);

    connect(acceptButton, &QPushButton::clicked, this, &QDialog::accept);
}