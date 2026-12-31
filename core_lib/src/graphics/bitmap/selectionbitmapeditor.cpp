#include "selectionbitmapeditor.h"

#include "bitmapimage.h"

#include <QRectF>
#include <QDebug>
#include <QImage>

SelectionBitmapEditor::SelectionBitmapEditor()
{
    mIsValid = false;
}

SelectionBitmapEditor::SelectionBitmapEditor(BitmapImage* bitmapImage)
{
    if (!bitmapImage) {
        invalidate(); return;
    }

    mBitmapImage = bitmapImage;
    mState = &mBitmapImage->mSelectionState;
    mIsValid = true;
    mRenderJob = renderWorker().generateId();
    mId += 1;
}

SelectionBitmapEditor::~SelectionBitmapEditor()
{
    qDebug() << "deinit SelectionBitmapEditor";
}

void SelectionBitmapEditor::invalidate()
{
    invalidateBitmapCache();
    if (mBitmapImage) {
        mBitmapImage->mSelectionState = SelectionBitmapState();
        mBitmapImage = nullptr;
    }
    mState = nullptr;
    mIsValid = false;
    renderWorker().cancelAndRemove(mRenderJob);
}

void SelectionBitmapEditor::invalidateBitmapCache()
{
    if (!mState || mState->transformedImage.isNull()) { return; }

    mState->transformedImage = QImage();
    mState->baseImageCache = QImage();
    mState->baseImageCacheInvalid = true;
}

void SelectionBitmapEditor::setSelection(const QRect& rect)
{
    if (!mIsValid) { return; }

    setSelection(QPolygon(rect.normalized()));
}

void SelectionBitmapEditor::setSelection(const QPolygon& polygon)
{
    mState->selectionGeometry = polygon;

    // Polygon bounds are geometric, where as image bounds are raster-based.
    // As such we adjust the bounds.
    mState->selectionImageBounds = polygon.boundingRect().adjusted(0, 0,-1,-1);

    Selection::resetTransformState(mState->transformState);
    QPointF anchor = Selection::resolveAnchor(mState->transformState, QPointF(), mState->selectionGeometry, 0);
    Selection::setAnchor(mState->transformState, anchor);

    createImageCache();
}

QRect SelectionBitmapEditor::selectionRect() const
{
    if (!mIsValid) { return QRect(); }
    return mState->selectionImageBounds;
}

QPolygon SelectionBitmapEditor::selectionPolygon() const
{
    if (!mIsValid) { return QPolygon(); }

    return mState->selectionGeometry;
}

bool SelectionBitmapEditor::jobRunning() const
{
    return renderWorker().jobRunning(mRenderJob);
}

qreal SelectionBitmapEditor::rotation() const
{
    if (!mIsValid) { return 0; }
    return mState->transformState.rotatedAngle;
}

qreal SelectionBitmapEditor::scaleX() const
{
    if (!mIsValid) { return 1; }
    return mState->transformState.scaleX;
}

qreal SelectionBitmapEditor::scaleY() const
{
    if (!mIsValid) { return 1; }
    return mState->transformState.scaleY;
}

QPointF SelectionBitmapEditor::translation() const
{
    if (!mIsValid) { return QPointF(); }

    return mState->transformState.translation;
}

QTransform SelectionBitmapEditor::transform() const
{
    if (!mIsValid) { return QTransform(); }
    return Selection::toTransform(mState->transformState);
}

void SelectionBitmapEditor::setTranslation(const QPointF& point)
{
    if (!mIsValid) { return; }
    mState->transformState.translation = point;
}

void SelectionBitmapEditor::setRotation(qreal rotationAngle)
{
    if (!mIsValid) { return; }
    mState->transformState.rotatedAngle = rotationAngle;
}

void SelectionBitmapEditor::setScale(qreal scaleX, qreal scaleY)
{
    if (!mIsValid) { return; }
    mState->transformState.scaleX = scaleX;
    mState->transformState.scaleY = scaleY;
}

void SelectionBitmapEditor::setSmoothTransform(bool smooth)
{
    if (!mIsValid) { return; }
    mState->smoothTransform = smooth;

    renderSelection();
}

bool SelectionBitmapEditor::belongsTo(int keyPos) const
{
    if (!mIsValid) { return false; }

    return keyPos == mBitmapImage->pos();
}

Selection::DragHandle SelectionBitmapEditor::resolveHandleMode(const QPointF& point, qreal selectionTolerance) const
{
    if (!mIsValid) { return Selection::DragHandle::NONE; }
    return Selection::hitHandle(mState->transformState, point, mState->selectionGeometry, selectionTolerance);
}

QPointF SelectionBitmapEditor::currentAnchorPoint() const
{
    if (!mIsValid) { return QPointF(); }
    return mState->transformState.anchorPoint;
}

void SelectionBitmapEditor::setTransformAnchor(const QPointF& anchorPoint)
{
    if (!mIsValid) { return; }
    Selection::setAnchor(mState->transformState, anchorPoint);
}

void SelectionBitmapEditor::translate(const QPointF& point, bool lockAxis)
{
    if (!mIsValid) { return; }
    Selection::translate(mState->transformState, point, lockAxis);
}

void SelectionBitmapEditor::rotate(qreal rotationAngle, qreal angleIncrement)
{
    if (!mIsValid) { return; }
    Selection::rotate(mState->transformState, rotationAngle, angleIncrement);
}

void SelectionBitmapEditor::scale(qreal scaleX, qreal scaleY)
{
    if (!mIsValid) { return; }
    Selection::scale(mState->transformState, scaleX, scaleY);
}

QPointF SelectionBitmapEditor::mapToSelection(const QPointF& point) const
{
    if (!mIsValid) { return QPointF(); }
    return Selection::mapToSelection(mState->transformState, point);
}

QPointF SelectionBitmapEditor::mapFromLocalSpace(const QPointF& point) const
{
    if (!mIsValid) { return QPointF(); }
    return Selection::mapFromLocalSpace(mState->transformState, point);
}

QPolygonF SelectionBitmapEditor::mapToSelection(const QPolygonF& polygon) const
{
    if (!mIsValid) { return QPolygonF(); }
    return Selection::mapToSelection(mState->transformState, polygon);
}

QPolygonF SelectionBitmapEditor::mapFromLocalSpace(const QPolygonF& polygon) const
{
    if (!mIsValid) { return QPolygonF(); }
    return Selection::mapFromLocalSpace(mState->transformState, polygon);
}

qreal SelectionBitmapEditor::angleFromPoint(const QPointF &point, const QPointF &anchorPoint) const
{
    if (!mIsValid) { return 0; }
    return Selection::angleFromPoint(mState->transformState, point, anchorPoint);
}

void SelectionBitmapEditor::createImageCache()
{
    if (!mIsValid) { return; }

    // Make sure the selection is valid before creating a cache
    if (!mState->selectionImageBounds.isValid()) {
        return;
    }

    if (!mState->baseImageCacheInvalid) {
        invalidateBitmapCache();
    }

    mState->baseImageCache = *mBitmapImage->copy(mState->selectionImageBounds, mState->selectionGeometry).image();
    mState->baseImageBounds = mState->selectionImageBounds;
    mState->baseImageCacheInvalid = false;
}

void SelectionBitmapEditor::resetTransformation()
{
    if (!mIsValid) { return; }
    Selection::resetTransformState(mState->transformState);
}

void SelectionBitmapEditor::resetSelectionProperties()
{
    if (!mIsValid) { return; }

    invalidate();
}

bool SelectionBitmapEditor::somethingSelected() const
{
    if (!mIsValid) { return false; }

    return mState->selectionGeometry.count() > 0;
}

bool SelectionBitmapEditor::isSelectionValid() const
{
    if (!mIsValid) { return false; }

    return somethingSelected() && (mState->selectionImageBounds.width() >= 1 && mState->selectionImageBounds.height() >= 1);
}

void SelectionBitmapEditor::flipSelection(bool flipVertical)
{
    if (!mIsValid) { return; }
    Selection::flip(mState->transformState, flipVertical);
}

void SelectionBitmapEditor::discardChanges()
{
    resetSelectionProperties();
}

void SelectionBitmapEditor::deleteSelection()
{
    if (!mIsValid) { return; }
    if (somethingSelected())
    {
        mBitmapImage->clear(mState->selectionImageBounds);
    }
}

QPointF SelectionBitmapEditor::resolveAnchorPoint(const QPointF& currentPoint, const qreal tolerance) const
{
    if (!mIsValid) { return QPointF(); }
    return Selection::resolveAnchor(mState->transformState, currentPoint, mState->selectionGeometry, tolerance);
}

bool SelectionBitmapEditor::isOutsideSelectionArea(const QPointF& point, qreal tolerance) const
{
    if (!mIsValid) { return true; }
    if (!somethingSelected()) { return true; }

    return Selection::isOutside(mState->transformState, point, mState->selectionGeometry, tolerance);
}

void SelectionBitmapEditor::renderSelection()
{
    if (!mIsValid) { return; }

    if (mState->baseImageCacheInvalid) {
        createImageCache();
    }

    BitmapSelectionRenderJob job;
    job.jobId = mRenderJob;
    job.baseCache = mState->baseImageCache;
    job.baseCacheBounds = mState->baseImageBounds;
    job.transform = Selection::toTransform(mState->transformState);
    job.smoothTransform = mState->smoothTransform;

    job.padding = mState->boundsPadding;

    renderWorker().requestJob(job);
}

void SelectionBitmapEditor::onRenderJobDone(int jobId)
{
    if (!mIsValid) { return; }

    if (jobId != mRenderJob) return;

    BitmapSelectionRenderResult result;
    if (renderWorker().tryGetResult(jobId, result)) {
        mState->transformedImage = result.transformedImage;
        mState->transformedImageBounds = result.transformedBounds;
    }
}

bool SelectionBitmapEditor::isValid() const
{
    if (!mIsValid) { return false; }

    return !mState->selectionGeometry.isEmpty();
}
