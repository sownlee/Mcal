# Guideline phát triển AUTOSAR Dio Driver — STM32F407

---

## Phần 1 — Giải thích tường minh SWS Dio Driver

### 1.1 Dio là gì, nằm ở đâu trong kiến trúc

Dio (Digital I/O) là module MCAL cấp thấp nhất, nằm **ngay trên** Port trong sơ đồ HuLa-ThoNV bạn có:

```
        HLD
 Dio.h → Dio_Cfg.h → Det.h
    ↑
 Dio.c → Dio_Cfg.c
    ↑
   (IP layer — Dio_Gpio_Ip)
    ↑
   HW (thanh ghi GPIOx thật)
```

Điểm khác biệt bản chất với Port: **Port cấu hình pin** (mode, pull, speed, AF...), còn **Dio chỉ đọc/ghi mức logic** của pin đã được Port cấu hình sẵn là GPIO. Đây là ranh giới trách nhiệm quan trọng nhất — nhớ điều này sẽ tránh 90% lỗi thiết kế khi copy code từ Port sang.

> **SWS_Dio_00061**: Dio không cung cấp API cấu hình/khởi tạo port structure — việc đó do Port làm.
> **SWS_Dio_00102**: User chỉ được gọi hàm Dio sau khi Port đã init xong, nếu không hành vi không xác định.

### 1.2 Ba khái niệm dữ liệu cốt lõi

| Khái niệm | Định nghĩa | SWS |
|---|---|---|
| **DIO channel** | 1 pin GPIO đơn lẻ | SWS_Dio_00128 |
| **DIO port** | Tập hợp channel được gom theo phần cứng (1 thanh ghi) — trên STM32F407 là GPIOA..GPIOI, mỗi port 16-bit | SWS_Dio_00053 |
| **DIO channel group** | Tập hợp con các bit *liền kề* trong 1 port, có `mask` + `offset` | SWS_Dio_00056 |

### 1.3 9 hàm API và ý nghĩa thật (không chỉ là chữ ký)

| Hàm | Làm gì | Điểm dễ sai khi code |
|---|---|---|
| `Dio_ReadChannel` | Đọc 1 bit từ IDR | Không phân biệt input/output — STM32F407 IDR đọc đúng cả 2 loại nên không cần fallback ODR |
| `Dio_WriteChannel` | Ghi 1 bit qua BSRR | ❌ Tuyệt đối không `ODR |= mask` — không atomic (SWS_Dio_00005) |
| `Dio_ReadPort` | Đọc nguyên IDR, mask theo độ rộng port | SWS_Dio_00104: nếu port hẹp hơn `Dio_PortLevelType`, phải zero hoá bit dư |
| `Dio_WritePort` | Ghi toàn port qua BSRR, không đụng input channel | SWS_Dio_00004/00108 — input channel "vật lý" tự động không bị ảnh hưởng vì BSRR chỉ tác động chân output |
| `Dio_ReadChannelGroup` | Đọc port → mask → dịch phải về LSB | Thứ tự: **mask trước, dịch sau** (SWS_Dio_00092/93) |
| `Dio_WriteChannelGroup` | Dịch trái theo offset → mask → ghi masked | Thứ tự ngược: **dịch trước, mask sau** (SWS_Dio_00090/91) |
| `Dio_FlipChannel` | Đọc mức hiện tại → đảo → ghi lại → trả về mức mới | Phải dùng lại `ReadChannel`/`WriteChannel` nội bộ, không tự chế logic riêng |
| `Dio_MaskedWritePort` | Ghi có chọn lọc theo Mask, phần còn lại (kể cả input) giữ nguyên | Dễ nhầm với `WriteChannelGroup` — khác nhau ở chỗ Mask không nhất thiết liền kề |
| `Dio_GetVersionInfo` | Trả thông tin version | SWS_Dio_00189: NULL pointer → raise DET, return ngay, không action |

### 1.4 Nguyên tắc bất biến xuyên suốt mọi hàm

- **SWS_Dio_00005** — atomic access: mọi write phải là 1 lệnh ghi thanh ghi duy nhất (BSRR), không được là chuỗi read-modify-write có thể bị ngắt giữa chừng.
- **SWS_Dio_00051** — không buffer dữ liệu, mọi thao tác là đồng bộ (synchronous), gọi xong có kết quả ngay.
- **SWS_Dio_00060** — mọi hàm read/write phải reentrant (nhiều caller gọi đồng thời không phá dữ liệu nhau) — hệ quả trực tiếp của việc dùng BSRR thay vì biến static trung gian.
- **SWS_Dio_91001** — bảng mã lỗi DET cố định 4 mã, không được thêm/bớt tùy tiện.

---

## Phần 2 — Guideline: từ SWS đến code chạy được trên STM32F407

Đây là quy trình 8 bước, đúng theo thứ tự quick-note của bạn.

### Bước 1 — Requirement Analysis: SWS → Excel function list

Đọc toàn bộ chương 8 (Functional Spec) + chương 9 (API spec) của `AUTOSAR_SWS_DIODriver.pdf`, trích ra bảng Excel với các cột:

| SWS ID | Tên hàm/Requirement | Input | Output | Điều kiện DET | Ghi chú triển khai |
|---|---|---|---|---|---|
| SWS_Dio_00133 | Dio_ReadChannel | ChannelId | Dio_LevelType | DIO_E_PARAM_INVALID_CHANNEL_ID | Đọc IDR |
| SWS_Dio_00134 | Dio_WriteChannel | ChannelId, Level | void | " | Ghi BSRR |
| ... | ... | ... | ... | ... | ... |

→ File Excel này là **input chốt** cho bước viết `Dio.h` — mỗi dòng = 1 chữ ký hàm + 1 test case tối thiểu sau này.

*(Tôi có thể tạo file Excel thật cho bạn nếu cần — nói tôi biết.)*

### Bước 2 — Xdm / EB tresos resource: liệt kê đủ node ECUC

Từ chương 11 của SWS (Configuration Specification), lập cây node đầy đủ:

```
Dio (EcucModuleDef)
├── DioGeneral (1)
│   ├── DioDevErrorDetect          : Boolean
│   ├── DioVersionInfoApi          : Boolean
│   ├── DioFlipChannelApi          : Boolean
│   ├── DioMaskedWritePortApi      : Boolean
│   └── DioEcucPartitionRef        : Reference (0..*)
└── DioConfig (1)
    └── DioPort (1..*)
        ├── DioPortId               : Integer  [0..4294967295], symbolic name
        ├── DioPortEcucPartitionRef : Reference (0..*)
        ├── DioChannel (0..*)
        │   ├── DioChannelId              : Integer, symbolic name
        │   └── DioChannelEcucPartitionRef: Reference (0..*)
        └── DioChannelGroup (0..*)
            ├── DioChannelGroupIdentification : String, symbolic name
            ├── DioPortMask                    : Integer [0..4294967295]
            ├── DioPortOffset                  : Integer [0..31]
            └── DioChannelGroupEcucPartitionRef: Reference (0..*)
```

Việc này quyết định file `.xdm` bạn sẽ tạo trong EB tresos — mỗi node ở trên tương ứng 1 field trong Module Definition Editor.

### Bước 3 — Hardware: STM32F407 có gì

Bảng thanh ghi GPIO thật, tra RM0090/datasheet STM32F407, chỉ liệt kê cái Dio **thật sự đụng tới**:

| Thanh ghi | Offset | Dio dùng để làm gì | Có atomic không |
|---|---|---|---|
| `IDR` | 0x10 | Đọc mức pin (input lẫn output) | Đọc — không cần atomic |
| `ODR` | 0x14 | KHÔNG dùng để ghi trực tiếp | — |
| `BSRR` | 0x18 | Ghi mọi thao tác set/reset | Có (thiết kế phần cứng atomic) |
| `MODER`, `OTYPER`, `OSPEEDR`, `PUPDR`, `AFRL/AFRH` | — | Dio **không đụng** — thuộc Port | — |

9 port vật lý: GPIOA..GPIOI, mỗi port 16-bit → khớp `Dio_PortLevelType = uint16`.

### Bước 4 — Mapping: node .xdm → hardware thật

Đây là bảng "keystone" nối bước 2 và bước 3 — chính là nội dung file `Dio_Gpio_Ip_Cfg.c` tôi đã viết ở trên:

```
DioPortId (xdm)  --0..8-->  Dio_Gpio_Ip_PortConfig[]  --> GPIOx_BASE (CMSIS)
DioChannelId (xdm) --0..143--> chia 16 lấy dư --> {port index, bit mask}
```

Quy tắc: **PortId phải khớp thứ tự A→I = 0→8**, **ChannelId dùng chung thang PA_00..PI_15 = 0..143** với Port module, để 2 module luôn "nói cùng ngôn ngữ" về 1 pin vật lý.

### Bước 5 — Xác định Variant hỗ trợ (SWS_Dio_00129)

| Variant | Khi nào chọn | Khác biệt trong code |
|---|---|---|
| **Pre-Compile** | Cấu hình cố định, không đổi runtime | Macro `#define`, mảng `const`, không có PBcfg riêng biệt link sau |
| **Link-Time** | Cấu hình đổi được lúc link | Symbol yếu (`extern`), địa chỉ resolve lúc link |
| **Post-Build** | 1 file .elf chạy nhiều biến thể ECU | Có nhiều bộ `Dio_<Variant>_PBcfg.c`, chọn lúc runtime qua con trỏ config |

STM32F407 dự án nhỏ/vừa → khuyến nghị **Pre-Compile only** (giống Port_Cfg.h bạn đang dùng: `PORT_PRECOMPILE_SUPPORT`), đơn giản hoá đáng kể — đúng như file tôi tạo (`DIO_PRECOMPILE_SUPPORT`).

### Bước 6 — Struct/Variable: đặt ở IP layer

Nguyên tắc: **Types không đổi theo config → header riêng, không có `[!CODE!]`.**
**Data đổi theo config → nằm trong `.c` được generate.**

```
Dio_Gpio_Ip_Types.h      ← struct tĩnh (đã viết ở trên)
Dio_Gpio_Ip_Cfg.h        ← macro số lượng + extern mảng (tuỳ config)
Dio_Gpio_Ip_Cfg.c        ← mảng const THẬT, sinh từ .xdm
```

Đừng đặt struct trong `Dio_Cfg.h` (High layer) — vì High layer chỉ nên có macro bật/tắt API và symbolic name, **không** nên biết chi tiết thanh ghi. Đây là nguyên tắc tách lớp bạn cũng thấy trong Port (`Port_Gpio_Ip_Types.h` khác `Port_Cfg.h`).

### Bước 7 — Viết template code lấy data → đổ vào struct

Công thức chung cho mọi file `.c` được generate:

```
[!LOOP "DioConfig/DioPort/*"!]                 ← duyệt từng container xdm
    [!VAR "x" = "node:value(./DioPortId)"!]    ← lấy giá trị 1 parameter
    [!LOOP "DioChannel/*"!]                    ← duyệt sub-container
[!CODE!]
    { ... giá trị C thật, ghép từ biến $x ... },
[!ENDCODE!]
    [!ENDLOOP!]
[!ENDLOOP!]
```

3 lỗi thường gặp khi viết loại template này (tôi đã tự mắc và sửa ở phần trước, nhắc lại để bạn tránh):
1. **Không tham chiếu member của 1 object `const` khác** làm initializer cho object `const` thứ hai — C không cho phép (`initializer element is not constant`). Giải pháp: chọn giá trị macro trực tiếp ngay trong template.
2. **Không hardcode tên module cũ** khi copy — luôn `grep -n "Port" Dio_*.c/.h` sau khi tạo xong để rà soát sót.
3. **Không tính toán số học (chia/dư) ở runtime** nếu template biết trước được — tính ngay lúc generate (`num:i($x mod 16)`) để runtime code chỉ còn phép đọc thẳng mảng, không tốn CPU cycle.

### Bước 8 — Mã lỗi, API ID, Type define

Bảng tổng hợp — copy thẳng vào `Dio.h`:

| Loại | Macro | Giá trị | Nguồn |
|---|---|---|---|
| **DET Error** | `DIO_E_PARAM_INVALID_CHANNEL_ID` | 0x0A | SWS_Dio_91001 |
| | `DIO_E_PARAM_INVALID_PORT_ID` | 0x14 | " |
| | `DIO_E_PARAM_INVALID_GROUP` | 0x1F | " |
| | `DIO_E_PARAM_POINTER` | 0x20 | " |
| **Service ID** | `DIO_SID_READ_CHANNEL` | 0x00 | SWS_Dio_00133 |
| | `DIO_SID_WRITE_CHANNEL` | 0x01 | SWS_Dio_00134 |
| | `DIO_SID_READ_PORT` | 0x02 | SWS_Dio_00135 |
| | `DIO_SID_WRITE_PORT` | 0x03 | SWS_Dio_00136 |
| | `DIO_SID_READ_CHANNEL_GROUP` | 0x04 | SWS_Dio_00137 |
| | `DIO_SID_WRITE_CHANNEL_GROUP` | 0x05 | SWS_Dio_00138 |
| | `DIO_SID_FLIP_CHANNEL` | 0x11 | SWS_Dio_00190 |
| | `DIO_SID_GET_VERSION_INFO` | 0x12 | SWS_Dio_00139 |
| | `DIO_SID_MASKED_WRITE_PORT` | 0x13 | SWS_Dio_00300 |
| **Type** | `Dio_ChannelType` | uint8 | SWS_Dio_00182 |
| | `Dio_PortType` | uint8 | SWS_Dio_00183 |
| | `Dio_LevelType` | uint8 (STD_LOW/STD_HIGH) | SWS_Dio_00185 |
| | `Dio_PortLevelType` | uint16 (STM32F407: 16-bit port) | SWS_Dio_00186 |
| | `Dio_ChannelGroupType` | struct {mask, offset, port} | SWS_Dio_00184 |

Toàn bộ bảng này đã có sẵn trong `Dio.h` tôi viết ở lượt trước — dùng làm checklist đối chiếu.

---

## Phần 3 — Template test

Test tối thiểu cho **mỗi hàm trong bảng Excel bước 1**, theo mẫu AAA (Arrange-Act-Assert), viết bằng Unity/CMock (phổ biến cho MCAL) hoặc thuần C nếu bạn chưa có framework:

```c
/* Test template — copy 1 khối này cho mỗi API trong Dio.h */

void test_Dio_WriteChannel_SetsPinHigh_WhenLevelIsStdHigh(void)
{
    /* Arrange */
    Dio_ChannelType channel = DioConf_DioChannel_LED1;  /* ví dụ PC_13 */

    /* Act */
    Dio_WriteChannel(channel, STD_HIGH);

    /* Assert */
    TEST_ASSERT_EQUAL_HEX32(
        (1U << 13),                          /* bit PC13 */
        GPIOC->ODR & (1U << 13)
    );
}

void test_Dio_ReadChannel_ReturnsStdLow_WhenPinIsLow(void)
{
    /* Arrange: giả lập IDR = 0 tại bit tương ứng (mock hoặc set thanh ghi giả lập) */
    GPIOC->IDR &= ~(1U << 13);

    /* Act */
    Dio_LevelType result = Dio_ReadChannel(DioConf_DioChannel_LED1);

    /* Assert */
    TEST_ASSERT_EQUAL(STD_LOW, result);
}

void test_Dio_ReadChannel_ReportsDet_WhenChannelIdInvalid(void)
{
    /* Arrange */
    Dio_ChannelType invalidChannel = DIO_GPIO_IP_NUM_OF_CHANNEL_CONFIG; /* out of range */

    /* Act */
    Dio_LevelType result = Dio_ReadChannel(invalidChannel);

    /* Assert */
    TEST_ASSERT_EQUAL(STD_LOW, result);
    TEST_ASSERT_EQUAL(1, Det_ReportError_Fake.call_count);
    TEST_ASSERT_EQUAL(DIO_E_PARAM_INVALID_CHANNEL_ID, Det_ReportError_Fake.arg3_val);
}
```

**Checklist test bắt buộc theo SWS, không được bỏ sót:**

| Nhóm test | SWS phải cover |
|---|---|
| Happy path mỗi API | SWS_Dio_00133...00300 (9 hàm) |
| DET error mỗi tham số sai | SWS_Dio_00074, 00075, 00114, 00189 |
| Không ảnh hưởng input channel khi WritePort/MaskedWritePort | SWS_Dio_00004, 00108, 00201 |
| Atomic — không có state trung gian bị đọc bởi thread khác | SWS_Dio_00005, 00060 (test bằng cách gọi song song 2 task nếu có RTOS) |
| Thứ tự mask/shift đúng chiều cho ReadGroup vs WriteGroup | SWS_Dio_00092/93 vs 00090/91 |
| FlipChannel trả đúng giá trị mới, không phải giá trị cũ | SWS_Dio_00191 |

---

## Tóm tắt quy trình 1 trang (để dán lên bảng)

```
1. Đọc SWS chương 8-9  →  bảng Excel (SWS ID | hàm | in/out | DET)
2. Đọc SWS chương 11   →  cây node .xdm (DioGeneral/DioConfig/DioPort/...)
3. Đọc datasheet MCU   →  bảng thanh ghi Dio thật sự dùng (IDR/BSRR)
4. Nối 2+3             →  bảng mapping DioPortId/DioChannelId → GPIOx+bit
5. Chọn Variant         →  Pre-Compile / Link-Time / Post-Build
6. Viết struct ở IP     →  Types.h (tĩnh) tách khỏi Cfg.h (theo config)
7. Viết template .c     →  LOOP node xdm → CODE ghép giá trị C
8. Định nghĩa lỗi/ID/type → copy bảng chuẩn vào Dio.h
9. Viết test theo checklist SWS ở trên
```
