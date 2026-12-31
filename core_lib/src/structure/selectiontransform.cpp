#include "selection.h"

#include "mathutils.h"

#include <QDebug>

namespace Selection
{
    void translate(TransformState& s, const QPointF& pos, bool lockAxis)
    {
        QPointF newPos = pos;
        if (lockAxis) {
            if (qAbs(pos.y()) > qAbs(pos.x())) {
                // Align to y axis
                newPos = QPointF(0, pos.y());
            } else {
                // Align to x axis
                newPos = QPointF(pos.x(), 0);
            }
        }

        s.translation = newPos;
    }

    void rotate(TransformState& s, qreal angle, qreal angleIncrement)
    {
        // Constrained rotation
        if (angleIncrement > 0) {
            s.rotatedAngle = qRound(angle / angleIncrement) * angleIncrement;
        } else {
            s.rotatedAngle = angle;
        }
    }

    void scale(TransformState& s, qreal sX, qreal sY)
    {
        // Enforce negative scaling when
        // deliberately trying to transform in negative space
        if (s.scaleX < 0) {
            sX = -sX;
        }
        if (qFuzzyIsNull(sX)) {
            // Scale must not become 0
            sX = 0.0001;
        }

        // Enforce negative scaling when
        // deliberately trying to transform in negative space
        if (s.scaleY < 0) {
            sY = -sY;
        }
        if (qFuzzyIsNull(sY)) {
            // Scale must not become 0
            sY = 0.0001;
        }

        s.scaleX = sX;
        s.scaleY = sY;
    }

    void flip(TransformState& s, bool vertical)
    {
        if (vertical)
        {
            s.scaleY = -s.scaleY;
        }
        else
        {
            s.scaleX = -s.scaleX;
        }
        // TODO (MrStevns): Why is this needed, The transform anchor shouldn't be any different?
        // setTransformAnchor(mOriginalRect.center());

        // calculateSelectionTransformation();
        // s.selectionTransform = toTransform(s);
    }

    void setAnchor(TransformState& s, const QPointF& point)
    {
        const QPointF& oldAnchorPoint = s.anchorPoint;
        QPointF newPos = mapToSelection(s, point);
        QPointF oldPos = mapToSelection(s, oldAnchorPoint);

        // Adjust translation based on anchor point to avoid moving the selection
        s.translation = s.translation - oldPos + newPos;
        s.anchorPoint = point;
    }

    QTransform toTransform(const TransformState& s)
    {
        QTransform t;
        t.translate(-s.anchorPoint.x(), -s.anchorPoint.y());
        QTransform t2;
        t2.translate(s.translation.x(), s.translation.y());

        QTransform r;
        r.rotate(s.rotatedAngle);
        QTransform scale;
        scale.scale(s.scaleX, s.scaleY);

        QTransform result;
        result = t * scale * r * t2;

        return result;
    }

    void resetTransformState(TransformState& s)
    {
        s = TransformState();
    }

    QPointF mapToSelection(const TransformState& s, const QPointF& point) { return toTransform(s).map(point); }
    QPointF mapFromLocalSpace(const TransformState& s, const QPointF& point) { return toTransform(s).inverted().map(point); }
    QPolygonF mapToSelection(const TransformState& s, const QPolygonF& polygon) { return toTransform(s).map(polygon); }
    QPolygonF mapFromLocalSpace(const TransformState& s, const QPolygonF& polygon) { return toTransform(s).inverted().map(polygon); }
}
