#ifndef X_DETAILS_H
#define X_DETAILS_H

#include <Qt>

static constexpr int ItemRole = Qt::UserRole + 1;

enum Item {Image, Header};

enum MetaData {DateRole = ItemRole + 1, ResolutionRole, CameraRole, IsoRole, LocationRole, LensRole};

#endif // X_DETAILS_H
