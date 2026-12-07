#pragma once

class IRender {
    public:
    virtual ~IRender() = default;

    virtual void showMap() const = 0;
};