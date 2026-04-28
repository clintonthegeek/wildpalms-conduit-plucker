#ifndef PLUCKERCHANNELSERIALIZER_H
#define PLUCKERCHANNELSERIALIZER_H

#include "pluckerchannel.h"

#include <QJsonObject>

namespace WildPalms::PluckerPlugin {

QJsonObject     pluckerChannelToJson(const PluckerChannel &channel);
PluckerChannel  pluckerChannelFromJson(const QJsonObject &json);

} // namespace WildPalms::PluckerPlugin

#endif // PLUCKERCHANNELSERIALIZER_H
