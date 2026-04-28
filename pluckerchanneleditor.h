#ifndef PLUCKERCHANNELEDITOR_H
#define PLUCKERCHANNELEDITOR_H

#include <QDialog>

#include "pluckerchannel.h"

namespace WildPalms::PluckerPlugin {

class PluckerChannelEditor : public QDialog
{
    Q_OBJECT
public:
    explicit PluckerChannelEditor(PluckerChannel channel, QWidget *parent = nullptr);
    PluckerChannel channel() const { return m_channel; }

private:
    PluckerChannel m_channel;
};

} // namespace WildPalms::PluckerPlugin

#endif // PLUCKERCHANNELEDITOR_H
