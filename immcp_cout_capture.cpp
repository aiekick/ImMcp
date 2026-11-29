#include "immcp_cout_capture.h"

#include "immcp.h"

#include <iostream>

namespace immcp {

CoutCapture::TeeBuffer::TeeBuffer(std::streambuf* apOriginal, Server* apServer, const std::string& aPrefix) : m_originalPtr(apOriginal), m_serverPtr(apServer), m_prefix(aPrefix) {
}

std::streambuf* CoutCapture::TeeBuffer::getOriginal() const {
    return m_originalPtr;
}

void CoutCapture::TeeBuffer::giveLine() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_line.empty()) {
        m_serverPtr->addLog(m_prefix + m_line);
        m_line.clear();
    }
}

CoutCapture::TeeBuffer::int_type CoutCapture::TeeBuffer::overflow(int_type aChar) {
    if (traits_type::eq_int_type(aChar, traits_type::eof())) {
        return traits_type::not_eof(aChar);
    }
    std::lock_guard<std::mutex> lock(m_mutex);
    const char character = traits_type::to_char_type(aChar);
    if (m_originalPtr != nullptr) {
        m_originalPtr->sputc(character);
    }
    m_takeChar(character);
    return aChar;
}

std::streamsize CoutCapture::TeeBuffer::xsputn(const char* aText, std::streamsize aCount) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_originalPtr != nullptr) {
        m_originalPtr->sputn(aText, aCount);
    }
    for (std::streamsize charIdx = 0; charIdx < aCount; ++charIdx) {
        m_takeChar(aText[charIdx]);
    }
    return aCount;
}

int CoutCapture::TeeBuffer::sync() {
    std::lock_guard<std::mutex> lock(m_mutex);
    return (m_originalPtr != nullptr) ? m_originalPtr->pubsync() : 0;
}

void CoutCapture::TeeBuffer::m_takeChar(char aChar) {
    if (aChar == '\n') {
        if (!m_line.empty() && (m_line.back() == '\r')) {
            m_line.pop_back();
        }
        m_serverPtr->addLog(m_prefix + m_line);
        m_line.clear();
    } else {
        m_line += aChar;
    }
}

CoutCapture::~CoutCapture() {
    stop();
}

bool CoutCapture::start(Server& aoServer) {
    if (isStarted()) {
        return false;
    }
    // std::make_unique is not available in c++11
    mp_coutTee = std::unique_ptr<TeeBuffer>(new TeeBuffer(std::cout.rdbuf(), &aoServer, std::string()));
    mp_cerrTee = std::unique_ptr<TeeBuffer>(new TeeBuffer(std::cerr.rdbuf(), &aoServer, "[cerr] "));
    std::cout.rdbuf(mp_coutTee.get());
    std::cerr.rdbuf(mp_cerrTee.get());
    return true;
}

void CoutCapture::stop() {
    if (!isStarted()) {
        return;
    }
    std::cout.rdbuf(mp_coutTee->getOriginal());
    std::cerr.rdbuf(mp_cerrTee->getOriginal());
    // a line not ended yet still reaches the logs
    mp_coutTee->giveLine();
    mp_cerrTee->giveLine();
    mp_coutTee.reset();
    mp_cerrTee.reset();
}

bool CoutCapture::isStarted() const {
    return (mp_coutTee != nullptr);
}

}  // namespace immcp
