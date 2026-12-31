#include "selection.h"
#include "mathutils.h"

#include <QVector2D>

namespace Selection
{
    QPointF resolveAnchor(const TransformState& s, const QPointF& currentPoint, const QPolygonF& selectionPolygon, qreal tolerance)
    {
        QPointF anchorPoint;
        if (selectionPolygon.count() < 3) { return anchorPoint; }

        QPolygonF projectedPolygon = mapToSelection(s, selectionPolygon);

        if (QLineF(currentPoint, projectedPolygon[0]).length() < tolerance)
        {
            anchorPoint = selectionPolygon[2];
        }
        else if (QLineF(currentPoint, projectedPolygon[1]).length() < tolerance)
        {
            anchorPoint = selectionPolygon[3];
        }
        else if (QLineF(currentPoint, projectedPolygon[2]).length() < tolerance)
        {
            anchorPoint = selectionPolygon[0];
        }
        else if (QLineF(currentPoint, projectedPolygon[3]).length() < tolerance)
        {
            anchorPoint = selectionPolygon[1];
        } else {
            anchorPoint = selectionPolygon.boundingRect().center();
        }

        return anchorPoint;
    }

    qreal angleFromPoint(const TransformState& s, const QPointF& point, const QPointF& anchorPoint)
    {
        return qRadiansToDegrees(MathUtils::getDifferenceAngle(mapToSelection(s, anchorPoint), point));
    }

    bool isOutside(const TransformState& s, const QPointF& point, const QPolygonF& polygon, qreal threshold)
    {
        QPolygonF projectedPolygon = mapToSelection(s, polygon);

        if (projectedPolygon.containsPoint(point, Qt::FillRule::WindingFill)) {
            return false;
        }

        for (QPointF polyPoint : projectedPolygon)
        {
            if (QLineF(point, polyPoint).length() < threshold) {
                return false;
            }
        }

        return true;
    }

    DragHandle hitHandle(const TransformState& s,
                         const QPointF &point,
                         const QPolygonF& polygon,
                         qreal selectionTolerance)
    {
        if (polygon.count() < 4)
        {
            return DragHandle::NONE;
        }

        QPolygonF projectedPolygon = mapToSelection(s, polygon);

        DragHandle moveMode = DragHandle::NONE;
        if (QLineF(point, projectedPolygon[0]).length() < selectionTolerance)
        {
            moveMode = DragHandle::TOP_LEFT;
        }
        else if (QLineF(point, projectedPolygon[1]).length() < selectionTolerance)
        {
            moveMode = DragHandle::TOP_RIGHT;
        }
        else if (QLineF(point, projectedPolygon[2]).length() < selectionTolerance)
        {
            moveMode = DragHandle::BOTTOM_RIGHT;
        }
        else if (QLineF(point, projectedPolygon[3]).length() < selectionTolerance)
        {
            moveMode = DragHandle::BOTTOM_LEFT;
        }
        else if (projectedPolygon.containsPoint(point, Qt::WindingFill))
        {
            moveMode = DragHandle::INSIDE;
        }

        return moveMode;
    }

    void scaleAroundAnchorPoint(TransformState& s,
                                Selection::DragHandle handle,
                                const QPolygonF& polygon,
                                const QPointF& currentPoint,
                                bool fixedAspectRatio)
    {
        QPolygonF projectedPolygon = mapToSelection(s, polygon);
        QVector2D currentPVec = QVector2D(currentPoint);

        qreal originWidth = polygon[1].x() - polygon[0].x();
        qreal originHeight = polygon[3].y() - polygon[0].y();

        QVector2D staticXAnchor;
        QVector2D staticYAnchor;
        QVector2D movingAnchor;
        if (handle == DragHandle::TOP_LEFT) {
            movingAnchor = QVector2D(projectedPolygon[0]);
            staticXAnchor = QVector2D(projectedPolygon[1]);
            staticYAnchor = QVector2D(projectedPolygon[3]);
        } else if (handle == DragHandle::TOP_RIGHT) {
            movingAnchor = QVector2D(projectedPolygon[1]);
            staticXAnchor = QVector2D(projectedPolygon[0]);
            staticYAnchor = QVector2D(projectedPolygon[2]);
        } else if (handle == DragHandle::BOTTOM_RIGHT) {
            movingAnchor = QVector2D(projectedPolygon[2]);
            staticXAnchor = QVector2D(projectedPolygon[3]);
            staticYAnchor = QVector2D(projectedPolygon[1]);
        } else { // BOTTOM_LEFT
            movingAnchor = QVector2D(projectedPolygon[3]);
            staticXAnchor = QVector2D(projectedPolygon[2]);
            staticYAnchor = QVector2D(projectedPolygon[0]);
        }

        QVector2D directionVecX = staticXAnchor - currentPVec;
        QVector2D directionVecY = staticYAnchor - currentPVec;

        // Calculates the signed distance
        qreal distanceX = QVector2D::dotProduct(directionVecX, (staticXAnchor - movingAnchor).normalized());
        qreal distanceY = QVector2D::dotProduct(directionVecY, (staticYAnchor - movingAnchor).normalized());

        qreal scaleX = distanceX / originWidth;
        qreal scaleY = distanceY / originHeight;
        if (fixedAspectRatio) {
            scaleY = scaleX;
        }

        scale(s, scaleX, scaleY);
    }
}
