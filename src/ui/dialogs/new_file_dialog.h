#ifndef NEW_FILE_DIALOG_H
#define NEW_FILE_DIALOG_H

#include <QDialog>

class QSpinBox;

class CNewFileDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CNewFileDialog(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());

    int GetWidth() const;
    int GetHeight() const;

private:
    QSpinBox* width_spinbox;
    QSpinBox* height_spinbox;
};

#endif // NEW_FILE_DIALOG_H
