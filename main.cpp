#include <iostream>
#include <vector>
#include <ModbusClientPort.h>
#include <ModbusClient.h>
#include <ModbusTcpPort.h>

// แปลง 2 regs → float (big-endian)
float regs_to_float_be(uint16_t hi, uint16_t lo) {
    union {
        uint32_t i;
        float    f;
    } u;
    u.i = (static_cast<uint32_t>(hi) << 16) | lo;
    return u.f;
}

int main() {
    // สร้าง TCP settings
    Modbus::TcpSettings tcp;
    tcp.host = StringLiteral("192.168.100.28");
    tcp.port = 502;
    tcp.timeout = 3000; // millisec

    // สร้าง Client Port (blocking mode)
    ModbusClientPort *clientPort = Modbus::createClientPort(Modbus::TCP, &tcp, true);
    
    if (!clientPort) {
        std::cerr << "Failed to create client port!\n";
        return 1;
    }

    // สร้าง Client บนหน่วย 1
    ModbusClient client(1, clientPort);

    int addresses[] = {2999, 3001, 3003, 3005, 3007, 3009};
    const char* names[] = {"Current A","Current B","Current C","Current N","Current G","Current AVG"};
    int count = sizeof(addresses)/sizeof(addresses[0]);
    
    std::vector<uint16_t> buff(2);

    std::cout << "Modbus Client started.\n";

    // อ่านค่า 10 รอบ
    for (int loop = 0; loop < 10; loop++) {
        std::cout << "\n--- Reading cycle " << (loop+1) << " ---\n";
        
        for (int i = 0; i < count; i++) {
            Modbus::StatusCode status = client.readHoldingRegisters(addresses[i], 2, buff.data());
            if (Modbus::StatusIsGood(status)) {
                float value = regs_to_float_be(buff[0], buff[1]);
                std::cout << names[i] << ": " << value << "\n";
            } else {
                std::cerr << names[i] << ": Error - " << clientPort->lastErrorText() << "\n";
            }
        }
    }
    
    delete clientPort;
    std::cout << "Done.\n";

    return 0;
}
