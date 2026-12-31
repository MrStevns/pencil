/*
Pencil2D - Traditional Animation Software
Copyright (C) 2005-2007 Patrick Corrieri & Pascal Naidon
Copyright (C) 2012-2020 Matthew Chiawen Chang
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; version 2 of the License.
This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/
#ifndef SELECTION_H
#define SELECTION_H

#include <QPointF>
#include <QRectF>
#include <QPolygonF>
#include <QTransform>
#include <QList>

namespace Selection
{
    struct TransformState {
        qreal scaleX = 1;
        qreal scaleY = 1;
        QPointF translation;
        qreal rotatedAngle = 0.0;
        QPointF anchorPoint;
    };

    enum class DragHandle
    {
        NONE,
        INSIDE,
        TOP_LEFT,
        TOP_RIGHT,
        BOTTOM_LEFT,
        BOTTOM_RIGHT
    };

    // Transformations
    void translate(TransformState& s, const QPointF& point, bool lockAxis);
    void rotate(TransformState& s, qreal angle, qreal angleIncrement);
    void scale(TransformState& s, qreal sX, qreal sY);
    void flip(TransformState& s, bool vertical);
    QTransform toTransform(const TransformState& s);
    void resetTransformState(TransformState& s);

    void setAnchor(TransformState& s, const QPointF& anchor);
    QPointF resolveAnchor(const TransformState& s, const QPointF& currentPoint, const QPolygonF& selectionPolygon, qreal tolerance);

    qreal angleFromPoint(const TransformState& s, const QPointF& point, const QPointF& anchorPoint);

    QPointF mapToSelection(const TransformState& s, const QPointF& p);
    QPointF mapFromLocalSpace(const TransformState& s, const QPointF& p);
    QPolygonF mapToSelection(const TransformState& s, const QPolygonF& polygon);
    QPolygonF mapFromLocalSpace(const TransformState& s, const QPolygonF& polygon);

    // Geometry
    bool isOutside(const TransformState& s,
                   const QPointF& point,
                   const QPolygonF& polygon,
                   qreal threshold);
    void scaleAroundAnchorPoint(TransformState& s,
                                Selection::DragHandle handle,
                                const QPolygonF& polygon,
                                const QPointF& currentPoint,
                                bool fixedAspectRatio);
    Selection::DragHandle hitHandle(const TransformState& s,
                         const QPointF &point,
                         const QPolygonF& polygon,
                         qreal selectionTolerance);

}

#endif // SELECTION_H
