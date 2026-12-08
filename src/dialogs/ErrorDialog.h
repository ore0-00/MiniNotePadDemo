#include<QDialog>

enum ERROR_CODE
{
    ILLEGAL_DIR,
    ILLEGAL_PARENT_DIR,
    PATH_IS_DIR,
    CFM_CREATE,
    CREATE_FAILED
};

class ErrorDialog : public QDialog
{
    private:

    public:
    ErrorDialog(ERROR_CODE code);
    ERROR_CODE Code();
};