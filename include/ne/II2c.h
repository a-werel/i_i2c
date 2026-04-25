#pragma once

#include <cstdint>

namespace ne {

class II2c {
public:
    struct Transaction {
        class SlaveAddress final {
        public:
            static constexpr uint8_t READ_MASK = 0x01u;

            SlaveAddress(uint8_t address, bool read) : data_{(address << 1u) | ((read) ? (READ_MASK) : (0u))} {}

            SlaveAddress() = delete;

            /**
             * @brief Data consists of read/nWrite bit in LSb and slave address in 7 MSb.
             *
             * @return uint8_t Value of data.
             */
            uint8_t data() { return data_; }

            /**
             * @brief Slave address. Only 7 LSb are valid. MSb is always 0.
             *
             * @return uint8_t Slave addres (7 bits).
             */
            uint8_t address() { return (data_ >> 1u); }

            bool read() { return (data_ & READ_MASK); }

        private:
            uint8_t data_;
        };

        SlaveAddress slaveAddress{0x0u, false};
        uint8_t registerAddress{0x0u};
        uint8_t size{0u};
        bool pending{false};

        uint8_t* pBuffer{nullptr};

        Transaction* pNext{nullptr};
    };

    /**
     * @brief Queues a transaction for execution. Sets transaction flag pending, which can be used for checking whether the transaction has completed. In case
     * of device not responding or no ACK, transaction execution is interrupted and not finished (pending flag is cleared).
     *
     * @param transaction Transaction queued for execution. Transaction can not be used until pending flag is cleared (successful or unsuccessful completion).
     */
    virtual void execute(Transaction& transaction) noexcept = 0;
};

}   // namespace ne