// 1. 通信用的紧缩结构体（只用于收发）
#pragma pack(1)
typedef struct {
    uint8_t  cmd;      // 1 byte
    uint32_t param;    // 4 bytes, 紧缩后紧跟 cmd
    uint16_t len;      // 2 bytes
} PackedMsg_t;         // 总长 7 bytes
#pragma pack()

// 2. 业务用的对齐结构体（内部处理用）
typedef struct {
    uint8_t  cmd;      // 1 byte + 3 bytes padding
    uint32_t param;    // 4 bytes
    uint16_t len;      // 2 bytes + 2 bytes padding
} AlignedMsg_t;        // 总长 12 bytes

// 接收后转换
void OnMessageReceived(const PackedMsg_t *pPacked) {
    AlignedMsg_t msg;  // 四字节对齐的业务结构体
    
    // 逐字段赋值（反序列化）
    msg.cmd   = pPacked->cmd;
    msg.param = pPacked->param;
    msg.len   = pPacked->len;
    
    // 后续业务逻辑使用 msg，安全且高效
    ProcessMessage(&msg);
}
