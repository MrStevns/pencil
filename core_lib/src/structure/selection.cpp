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
#include "selection.h"

#include "mathutils.h"

#include <QVector2D>
#include <QDebug>

#include <QPolygon>

// SelectionTransformEditor::SelectionTransformEditor()
// {
//     mIsValid = false;
// }

// SelectionTransformEditor::SelectionTransformEditor(SelectionTransformState* state) : mState(state)
// {
//     if (!state) {
//         invalidate(); return;
//     }

//     // The Editor is valid when it has been created with a SelectionState and the ptr is valid
//     mIsValid = true;
// }

// SelectionTransformEditor::~SelectionTransformEditor()
// {
//     qDebug() << "SelectionTransformEditor destroyed";

//     invalidate();
// }

// void SelectionTransformEditor::invalidate()
// {
//     mIsValid = false;
//     mState = nullptr;
// }

// void SelectionTransformEditor::resetState()
// {
//     if (!mState) { return; }
//     *mState = SelectionTransformState();
// }

// void SelectionTransformEditor::deselect()
// {
//     resetState();
//     mIsValid = false;
//     mAspectRatioFixed = false;
//     mLockAxis = false;
// }

// void SelectionTransformEditor::calculateSelectionTransformation()
// {
//     QTransform t;
//     t.translate(-mState->anchorPoint.x(), -mState->anchorPoint.y());
//     QTransform t2;
//     t2.translate(mState->translation.x(), mState->translation.y());

//     QTransform r;
//     r.rotate(mState->rotatedAngle);
//     QTransform s;
//     s.scale(mState->scaleX, mState->scaleY);
//     mState->selectionTransform = t * s * r * t2;
// }
