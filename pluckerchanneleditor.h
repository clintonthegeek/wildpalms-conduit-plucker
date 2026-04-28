#ifndef PLUCKERCHANNELEDITOR_H
#define PLUCKERCHANNELEDITOR_H

#include <QDialog>

#include "pluckerchannel.h"

class QCheckBox;
class QComboBox;
class QLineEdit;
class QSpinBox;

namespace WildPalms::PluckerPlugin {

class PluckerChannelEditor : public QDialog
{
    Q_OBJECT
public:
    explicit PluckerChannelEditor(PluckerChannel channel,
                                    QWidget        *parent = nullptr);
    PluckerChannel channel() const;

private:
    void buildUi();
    void loadFromChannel();
    void writeToChannel();

    PluckerChannel m_channel;

    QLineEdit  *m_name           = nullptr;
    QLineEdit  *m_homeUrl        = nullptr;
    QSpinBox   *m_maxDepth       = nullptr;
    QCheckBox  *m_stayOnHost     = nullptr;
    QCheckBox  *m_depthFirst     = nullptr;
    QCheckBox  *m_noImages       = nullptr;
    QSpinBox   *m_bpp            = nullptr;
    QSpinBox   *m_maxWidth       = nullptr;
    QSpinBox   *m_maxHeight      = nullptr;
    QComboBox  *m_compression    = nullptr;
    QLineEdit  *m_category       = nullptr;
    QSpinBox   *m_updateFrequency= nullptr;
    QComboBox  *m_updatePeriod   = nullptr;
    QCheckBox  *m_updateEnabled  = nullptr;
};

} // namespace WildPalms::PluckerPlugin

#endif // PLUCKERCHANNELEDITOR_H
