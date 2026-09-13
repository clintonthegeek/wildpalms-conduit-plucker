#ifndef PLUCKERBLOBBACKEND_H
#define PLUCKERBLOBBACKEND_H

#include <QHash>
#include <QList>
#include <QObject>
#include <QString>

#include <kalburator/blob/iblobbackend.h>

#include "pluckerchannel.h"

namespace WildPalms::PalmSync {
class IPalmDatabaseAccess;
}

namespace WildPalms::PluckerPlugin {

class PluckerFetcher;

/**
 * Source-only IBlobBackend exposing two collections:
 *   - "plucker:channels"  one record per due channel; blob = .pdb bytes
 *   - "plucker:bootstrap" SysZLib + viewer PRC bytes when device lacks
 *                         the "Plucker" DB
 *
 * Read-only on createRecord / updateRecord / deleteRecord.
 */
class PluckerBlobBackend : public Kalburator::Sync::IBlobBackend
{
    Q_OBJECT
public:
    PluckerBlobBackend(QList<PluckerChannel>                 channels,
                        PluckerFetcher                       *fetcher,
                        WildPalms::PalmSync::IPalmDatabaseAccess *device,
                        QByteArray                            sysZLibBytes,
                        QByteArray                            viewerBytes,
                        QObject                              *parent = nullptr);
    ~PluckerBlobBackend() override;

    // ===== Identity =====
    QString backendId() const override   { return QStringLiteral("plucker"); }
    QString displayName() const override { return QStringLiteral("Plucker"); }
    bool    isAvailable() const override { return true; }

    // ===== Collections =====
    QList<Kalburator::Sync::CollectionInfo> availableCollections() override;
    Kalburator::Sync::CollectionInfo collectionInfo(const QString &collectionId) override;
    QString createCollection(const Kalburator::Sync::CollectionInfo &info) override;

    // ===== Records =====
    QList<Kalburator::Sync::BackendRecord> loadRecords(const QString &collectionId) override;
    std::optional<Kalburator::Sync::BackendRecord> loadRecord(const QString &recordId) override;
    QString createRecord(const QString &collectionId,
                          const Kalburator::Sync::BackendRecord &record) override;
    bool    updateRecord(const Kalburator::Sync::BackendRecord &record) override;
    bool    deleteRecord(const QString &recordId) override;

    // ===== Change detection =====
    QList<Kalburator::Sync::BackendRecord> modifiedSince(
        const QString &collectionId, const QDateTime &since) override;
    QStringList deletedSince(const QString &collectionId,
                              const QDateTime &since) override;

    // ===== Plucker-specific =====
    QList<PluckerChannel> channels() const { return m_channels; }

private:
    QList<Kalburator::Sync::BackendRecord> loadChannelRecords();
    QList<Kalburator::Sync::BackendRecord> loadBootstrapRecords();

    QList<PluckerChannel>                       m_channels;
    PluckerFetcher                             *m_fetcher;     // borrowed
    WildPalms::PalmSync::IPalmDatabaseAccess   *m_device;      // borrowed (may be null)
    QByteArray                                  m_sysZLibBytes;
    QByteArray                                  m_viewerBytes;
};

} // namespace WildPalms::PluckerPlugin

#endif // PLUCKERBLOBBACKEND_H
