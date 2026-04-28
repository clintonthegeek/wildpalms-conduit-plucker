#include "pluckerchanneleditor.h"

namespace WildPalms::PluckerPlugin {

PluckerChannelEditor::PluckerChannelEditor(PluckerChannel channel, QWidget *parent)
    : QDialog(parent), m_channel(std::move(channel))
{
    // Real implementation lands in Task 8.
}

} // namespace WildPalms::PluckerPlugin
