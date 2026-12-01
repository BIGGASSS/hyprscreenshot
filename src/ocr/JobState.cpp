#include "JobState.hpp"

void OCR::CJobState::invalidate() {
    m_dirty = true;
}

void OCR::CJobState::clear() {
    m_dirty     = false;
    m_discarded = m_running;
}

bool OCR::CJobState::shouldStart() const {
    return m_dirty && !m_running;
}

void OCR::CJobState::start() {
    m_dirty     = false;
    m_running   = true;
    m_discarded = false;
}

bool OCR::CJobState::finish() {
    m_running = false;
    return !m_discarded;
}

bool OCR::CJobState::current() const {
    return !m_dirty && !m_running;
}
