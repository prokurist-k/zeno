#include "new_file_dialog.h"
#include <QBoxLayout>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QSpinBox>
#include <qmessagebox.h>

CNewFileDialog::CNewFileDialog(QWidget* parent, Qt::WindowFlags f)
    : QDialog(parent, f)
{
    setWindowTitle("New File");

    width_spinbox = new QSpinBox(this);
    width_spinbox->setRange(1, 4096);
    width_spinbox->setValue(32);
    width_spinbox->setSuffix(" px");

    height_spinbox = new QSpinBox(this);
    height_spinbox->setRange(1, 4096);
    height_spinbox->setValue(32);
    height_spinbox->setSuffix(" px");

    QFormLayout* form_layout = new QFormLayout();
    form_layout->addRow("Width:", width_spinbox);
    form_layout->addRow("Height:", height_spinbox);

    QDialogButtonBox* dialog_button_box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(dialog_button_box, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(dialog_button_box, &QDialogButtonBox::rejected, this, &QDialog::reject);

    QVBoxLayout* main_layout = new QVBoxLayout();
    main_layout->setSizeConstraint(QLayout::SetFixedSize);
    main_layout->addLayout(form_layout);
    main_layout->addWidget(dialog_button_box);

    setLayout(main_layout);
}

int CNewFileDialog::GetWidth() const
{
    return width_spinbox->value();
}

int CNewFileDialog::GetHeight() const
{
    return height_spinbox->value();
}
