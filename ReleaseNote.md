# SVEMS Development History
v0.1.0 : 개발환경 구축
    ESP32-S3 DevKitC 개발환경 구축
    VS Code + PlatformIO 설정 완료
    프로젝트 생성
    platformio.ini 기본 설정
    USB CDC 문제 해결 (ARDUINO_USB_CDC_ON_BOOT=1)
    빌드 성공
    업로드 성공
    Serial Monitor 정상 출력
    ESP32와 첫 번째 통신 성공
v0.1.1 : SystemInfo
    SystemInfo 모듈 생성
    Hardware Diagnostic 구현
    Flash/PSRAM 검증
    Heap/SDK 정보 출력
    프로젝트 모듈화 시작
v0.1.2
    ESP32-S3 DevKitC(N16R8) 지원
    WS2812 RGB LED(GPIO38) 제어 성공
    StatusLED 클래스 구현
    Begin(), Task(), SetState() 인터페이스 확립
    PlatformIO에서 Build / Upload / Serial Monitor 정상 동작 확인
    상태별 LED 색상 순환 테스트 완료
v0.1.3: RS485 통신 계층 구축
    Logger 모듈 생성
    RS485 Driver 기본 구조 생성
    Common 모듈 생성
        Pins.h
        Version.h
        Types.h
    GPIO 하드코딩 제거
    Core 폴더 생성
        System.h
        System.cpp
    프로젝트 구조 리팩터링
v0.1.4: EPEVER Modbus 프레임 송신,CRC16 구현
    CRC16 클래스 작성
    Modbus CRC16 알고리즘 구현
    CRC 검증 완료 (F7CA)
    프로젝트 개발 원칙 수립
        검증 우선
        계층 구조 유지
        재사용 가능한 모듈 설계
v0.1.5: Modbus RTU 송신 성공
v0.1.6: MPPT와 최초의 양방향 통신 성공
    Config.h 생성
    Pins.h 리팩터링
    GPIO 매직 넘버 제거
    MODBUS_BAUDRATE 적용
    EpeverRegisters.h 작성
    lib/Epever 폴더 생성
    Epever.h
    Epever.cpp
    Begin() 구현
    Getter 함수 뼈대 작성
    빌드 성공
    main.cpp에서 Epever::Begin() 호출 및 Driver Ready 로그 확인
v0.1.7: Battery / PV Driver 완성
    EpeverRealtimeData 구조체 생성
    EpeverStatus 구조체 생성
    ReadBattery() 완성
    Epever::Data 캐시에 실제 배터리 전압 저장
    ModbusRTU 계층 정리
    RS485 / MODBUS 로그 역할 분리
    main.cpp에서 캐시 데이터를 이용한 출력 확인
    실제 MPPT에서 12.38V 읽기 성공
v0.1.8 : 안정적인 Modbus 통신 계층
    ReceiveFrame()
    CRC Verify
    Modbus Exception 처리
    Expected Length 자동 계산
    응답의 Slave ID/Function Code 검증 정리
v0.1.9 : EPEVER Driver 완성(PV, Battery, Load)
    EpeverData 하나로 통합 완료
    online / lastUpdate 추가 완료
    ReadRegisters() 선언 이름 일치
    ReadLoad / ReadTemperature / ReadSOC 선언 추가 완료
    static EpeverData Data 선언 완료
    Epever Driver 구조 정리
    Update() 구조 확립
    DeviceManager 설계 시작
    Epever::Begin() 추가
    Data Cache 구조 완성
v0.2.0 : 차량 에너지 관리 코어
    RegisterMap 기반으로 코드 리팩터링
    Solar 구조 변경
    Battery 구조 변경
    DeviceManager 완료
    Scheduler 클래스 생성
    DeviceManager가 Scheduler를 호출하도록 변경
    Scheduler가 1초 주기로 Epever::Update() 실행
v0.2.1
    RS485 Driver 안정화
    Modbus RTU 통신 안정화
    CRC 검증 완료
    Epever Driver 분리
    RegisterMap 적용
    DeviceManager 구축
    Poll Scheduler 구축
    실장 테스트 성공 (1초 Solar / 5초 Battery Poll 확인)
v0.2.2 : Poll Task 분리
v0.2.3 : Poll 결과 처리 및 Logger 분리
v0.2.4 : Device Health(통신 상태, 오류 횟수)
    updated 플래그를 별도 구조체로 분리
    Logger를 Service Layer로 이동
    Poll과 Service의 역할을 분리하기 시작
    ClearUpdates()를 통해 이벤트 소비 모델의 기반 마련
    NO Response 해결
    Retry 제거
    CRC 안정
    통신 속도 안정
    SVEMS v0.2.4
    RS485 Driver Stable
    Modbus RTU Stable
    PV/Battery Read Stable
    Timeout Fixed
    Receive Engine Fixed
v0.2.5 : SVEMS의 실시간 데이터 계층(Data Acquisition Layer) 완성
    DataManager 리팩터링 1단계 진행 중
    SolarData, BatteryData, LoadData, TemperatureData 구조 분리 완료
    DataManager.cpp에 정적 인스턴스 4개 정의 완료
    ClearUpdates() 구현 완료
    빌드 성공
    ReadSolar() 데이터를 DataManager::Solar 기반으로 변경 후 정상 동작 확인
    ReadBattery() 데이터도 DataManager로 이동 후 로그 정상 출력 확인
    현재 로그에서 PV와 Battery 값이 정상적으로 읽히는 상태
    LoadData 구현
    ReadLoad() 구현 및 검증
    TemperatureData 구현
    ReadTemperature() 구현 및 검증
    Common/Units.h로 변환 함수 통합
    실제 EPEVER Tracer3906BP에서 Load/Temperature/Soc 값 검증 완료
    Scheduler 구조에 자연스럽게 통합 가능함을 확인
v0.3.0 : Display/UI 계층
    DisplayLayout
    DisplayTheme
    DisplayPages
    DisplayTypes
    Main 화면의 구조 설계
    각 DrawXXX() 함수의 역할 정의
v0.3.1 : Display Theme
    ✔ DisplayTheme
    ✔ DisplayThemeTests
    Display Framework
    ───────────────
    DisplayPages        ✔
    DisplayLayout       ✔
    DisplayTypes        ✔
    DisplayTheme        ✔

    Tests
    ───────────────
    DisplayTests        23 PASS
    DisplayThemeTests   25 PASS
    TOTAL               48 PASS
v0.3.2 : Display Model
    ✔ DisplayPages
    ✔ DisplayLayout
    ✔ DisplayTypes
    ✔ DisplayTheme
    ✔ DisplayModel
    DisplayTests        23 PASS
    DisplayThemeTests   25 PASS
    DisplayModelTests   42 PASS
    -----------------------------
    TOTAL               90 PASS
v0.3.3 : Display Connecting
    ILI9341V 초기화 성공
    SPI 통신 정상
    배선 정상
    CS/DC/RST 모두 정상
    백라이트 PWM 정상
    해상도 320×240 정상 (LCD width : 320, LCD height : 240)
    LovyanGFX 설정도 거의 맞음
v0.3.4 : TFTRenderTarget
    TFTRenderTarget 완성
    DisplayRenderer를 단 한 줄도 수정하지 않고 TFT 연결 성공
    DisplayModel → DisplayRenderer → TFTRenderTarget → ILI9341 전체 파이프라인 검증
    Header, Divider, Row Layout 정상 동작 확인
    DrawText() / DrawValue() / FormatValue() 정상 동작 확인
v0.4.0 : Design Rule
v0.4.1 : Charging Status Parser
    Display Framework
    Page Manager
    Overview
    Solar Page
    Dynamic Rendering
    Page Clear
v0.4.2 : Charging Status DataManager
v0.4.3 : Charging Status Display
v0.4.4 : Renderer Framework
    Renderer Framework Completed
    Generic Page Change Detection
    Unified Value/Text Rendering
    Overview Rendering Completed
v0.4.5 : Overview Energy Status
v0.4.6 :Display Refactoring
    HeaderWidget 분리
        DrawEnergy()
        DrawTime()
        DrawStatus()
    Renderer에서 HasTextChanged()로 변경 감지
    변경된 항목만
        FillRect()
        DrawTextBg()
v0.4.7 SVEMS Display Engine v0.4.7 (Overview Refactoring)
v0.5.0 Device Layer
    DS3231 연동
    SHT40 연동
    실제 센서 데이터 표시
    DS3231 Driver Complete
    SHT40 Driver Complete
    SVEMS 최초의 Device Layer 완성
    Device
    ↓
    Service
    ↓
    DataManager
    ↓
    Display
    전체 데이터 파이프라인이 실제 하드웨어에서 검증됨.
v0.5.0 : EPEVER Full Status
v0.5.1 RTC Service
    DS3231 Driver Complete
    RTC Display
    Header Real-time Clock
v0.5.2  Environment Layer
    SHT40 Device Driver 완료
    EnvironmentService 추가
    DataManager(Environment) 추가
    DisplayModelBuilder 연동
    LCD 실시간 Cabin Temperature/Humidity 표시
    SVEMS 최초의 환경(Environment) 데이터 파이프라인 완성
    SHT40
        ↓
    EnvironmentService
        ↓
    DataManager
        ↓
    DisplayModel
        ↓
    Renderer
        ↓
    LCD
v0.5.3 Device Framework
    Device Layer Refactoring
    Generic Device Pattern
    Driver Standardization
v0.5.4
## 2026-08-01
    - DS3231 Driver Complete
    - SHT40 Driver Complete
    - Real-time Clock displayed on LCD
    - Real-time Cabin Temperature displayed on LCD
    - Real-time Cabin Humidity displayed on LCD
v0.5.4.1 Renderer Optimization & Display Stability
## 2026-08-02
    DisplayText Framework 완성
    DisplayText Color 적용
    Stage / Input Status 표시 완료
    모든 페이지에 m_pageChanged 반영
    반복 조건을 ShouldDraw()로 통합
    빌드 성공
    ESP32 업로드 성공
    LCD 페이지 전환 정상
    Solar / Battery / Load / Temperature 값 정상 출력
    변경된 항목만 갱신하는 구조 유지
    Battery Status는 적산계/BMS 연동 전까지 의도적으로 보류
    HeaderData 모델 추가
    Header 시간 문자열을 자체 버퍼로 안전하게 보관
    BuildHeader()에서 Time / Status / Energy 생성
    Renderer는 HeaderData만 소비
    Time 생성 로직을 Builder로 이동
    Status 생성 로직을 Builder로 이동
    Energy 생성 로직을 Builder로 이동
    DrawHeader() 인자 단순화
    BuildTimeText() 제거
    BuildStatus() 제거
    DrawHeaderStatus() 제거
    BuildEnergyDisplay() 제거
    DrawHeaderStatus() 제거
    Header Static 호출을 DrawStatic()으로 일원화
    빌드 성공
    LCD 정상
    TimeService / DataManager
            ↓
    DisplayModelBuilder::BuildHeader()
            ↓
    DisplayModel::HeaderData
            ↓
    Renderer::DrawHeader()
            ↓
    HeaderWidget
v0.5.4.2 UI Framework Enhancement
    Header
        HeaderData 도입
        BuildHeader()
        Legacy 제거
        Renderer 단순화
    Footer
        FooterWidget 정리
        실제 페이지 번호 표시
        하드코딩 제거
        Renderer 단순화
    Architecture
        Driver
            ↓
        Service
            ↓
        DataManager
            ↓
        DisplayModelBuilder
            ↓
        DisplayModel
            ↓
        Renderer
            ↓
        Widget
v0.5.5 WifiServicde
    ✅ WiFi Service
        비차단 연결
        자동 재접속
        Header Status
    ✅ NTP Service
        NTP 동기화
        한국 시간 적용
        비차단 처리
    ✅ RTC 자동 보정
        DS3231 기록
        TimeService 즉시 갱신
        LCD 즉시 반영
        초 단위까지 정확한 동기화
        날짜 Tick 보강
        윤년 처리
        24시간 자동 재동기화
        오프라인 지속 운전
        RTC 재보정 정책 검증
v0.5.6 Touch Device & System Page Enhancement
    ✅ FT6336G 터치 IC 인식 (0x38)
    ✅ TouchDevice Driver 완료
    ✅ TouchManager Framework 완료
    ✅ 좌표 변환(Calibration) 완료
    ✅ Pressed / Released 이벤트 완료
    ✅ Tap 이벤트 완료
    ✅ 초기화 중복 제거
    ✅ 좌표 정규화
    ✅ Rect HitTest
    ✅ Footer HitTest
    ✅ Footer Navigation
    ✅ UiAction
    ✅ WidgetEventManager
    ✅ Footer Previous / Next 페이지 전환
    ✅ Footer Center Action 예약
    ✅ 본문 터치와 Footer 터치 분리
    ✅ RSSI 표시
    ✅ RS485 / Modbus Status
    ✅ Heap
    ✅ Uptime
    ✅ Polling Enable Switch
    ✅ Test/Vehicle Mode 분리
    ✅ v0.5.6 빌드 성공
    ✅ 모든 기존 테스트(Display, Theme, Model, Renderer) PASS 유지  
v0.5.7 implement Quantumcat BMS UART protocol parser
    Y케이블 설계
    핀 분석
    GND 찾기
    UART 후보 찾기
    GPIO 변경
    ESP32 재부팅 해결
    분압회로 설계
    96바이트 프레임 정상 수신
    헤더 동기화 정상
    Big-endian float 해석 정상
    셀 4개 전압 정상
    팩 전압과 셀 합계 일치
    SOC와 잔여 용량 관계 일치
    방전 전류 음수 표기 정상
    세 온도값 정상
    Touch 및 페이지 전환과 충돌 없음
    Wi-Fi/NTP와 병행 동작 정상
v0.5.8 
    ✅ Temperature 데이터 소스별 Status 분리
    ✅ Controller / Controller Board 데이터 분리
    ✅ PowerBank Battery / BMS / External 온도 구조 확보
    ✅ Temperature 기본 페이지 → Cabin / Battery / BMS / Controller
    ✅ Overview의 Cabin Temperature / Humidity 유지
    ✅ ControllerBattery를 EPEVER 진단 데이터로 독립 보존
    ✅ 빌드 / LCD / Touch / Page 전환 정상
v0.5.9 
    통신 안정화 + timeout 수정 + Offline 누적 진단
    12h continuous vehicle test: 0 offline events
    정상 Poll 지연
        ↓
    허용된 Timeout 범위 안
        ↓
    Online 유지

    실제 통신 단절
        ↓
    Timeout 초과
        ↓
    Offline 전환
        ↓
    SYSTEM DTL 카운터 +1

    통신 복구
        ↓
    Online 자동 복귀
v0.6.0 Phase 1 : IoT Service & HttpTransport Framework
    1. Telemetry Debug Snapshot 확장
    - Solar + Online
    - Battery/BMS + Online
    - Environment
    - Wi-Fi/RSSI
    - RS485 / Modbus
    - Offline Counters
    2. 실제 값 검증
    3. JSON Serializer 설계
    4. 이후 HTTP / MQTT 전송 방식 검토

    TelemetryData Framework → TelemetryBuilder → TelemetryJson → HttpTransport까지 기반 계층 완성.
    v0.6.0 — HTTP Transport Phase 2
    1. Windows PC에 Python SVEMS Test Server 구성
    2. /telemetry POST 엔드포인트 생성
    3. JSON 수신 → 콘솔 출력
    4. 200 OK 응답
    5. HttpTransport에 실제 HTTPClient POST 구현
    6. ESP32 → Wi-Fi → PC 전송 실증
    
    HTTP  python test server에 실제 전송 성공
    2026-08-10
    FreeRTOS Worker Task ✅
    Queue 기반 비동기 전송 ✅
    Core 분리 ✅
    HTTP blocking 격리 ✅
    멀티코어 공유 상태 보호 ✅
    Retry/Backoff ✅
    Telemetry HTTP 상태 노출 ✅
    서버 장애 감지 ✅
    Scheduler 영향 없음 ✅
    서버 복구 후 자동 Recovery ✅
    DataManager
        ↓
    TelemetryBuilder
        ↓
    TelemetryData
        ↓
    IoTService
        ↓
    TelemetryJson
        ↓
    HttpTransport
        ↓
    FreeRTOS Queue
        ↓
    HttpWorker (Core 0)
        ↓
    Python HTTP Server
v0.6.0 Phase 2 : Server-side Telemetry Framework
    HTTP Server Framework       ✅
    POST /telemetry             ✅
    GET /health                 ✅
    GET /telemetry/latest       ✅
    Thread-safe Latest Data     ✅
    SQLite DB 생성              ✅
    Telemetry Schema            ✅
    Timestamp / ReceivedAt      ✅
    Telemetry INSERT            ✅
    실제 데이터 저장 검증       ✅
    POST /telemetry
        → ESP32 Telemetry 수신
        → latest_telemetry 갱신
        → SQLite 저장

    GET /health
        → 서버 상태 확인

    GET /telemetry/latest
        → 최신 Telemetry 조회

    GET /telemetry/history
        → 최근 100건

    GET /telemetry/history?limit=50
        → 최근 50건

    GET /telemetry/history?from=...
        → 지정 시각 이후

    GET /telemetry/history?from=...&to=...
        → 지정 시간 범위
    Server REST API Framework
    ├─ SQLite Telemetry 저장
    ├─ Latest API
    ├─ Raw History API
    ├─ Aggregate History API
    ├─ Metric Framework
    ├─ Range Framework
    ├─ Solar Power History
    ├─ Cabin Temperature History
    ├─ Cabin Humidity History
    └─ refreshHistory()
v0.6.1 python http server
    **2026-08-11**
    **SQLite 저장 → History API → 시간 범위 조회 → Aggregation → 공통 Metric → Chart.js → 10분/1시간/6시간/24시간 → Solar/온도/습도 History → 공통 Loader → refreshHistory()
    과거 날짜 → 해당 날짜 전체 기준 Samples / Coverage
    오늘 → 자정부터 현재 시각까지의 기대 샘플 기준
    최초 Dashboard 진입 → 오늘 값 자동 표시
    < > 이동 → 해당 날짜에 맞게 자동 변경
    달력 선택 / 직접 입력 → 정상 변경
    오늘 버튼 → LIVE Counter로 복귀하면서 오늘 Coverage 표시
    모바일/PC 동일 동작
    Solar → 실시간 Voltage / Current / Power / Charge Stage
    Environment → 실시간 Temperature / Humidity
    Battery/BMS → 아직 미연결이지만 데이터 구조와 카드까지 준비 완료
    System → RS485 / Modbus / WiFi / HTTP / BMS 상태
    Communication → Offline/HTTP Counter + 날짜별 통계
    DATA → Samples / Coverage
    History → 10분 / 1시간 / 6시간 / 24시간 + 과거 날짜 조회
    과거 날짜와 Communication 통계 연동
    오늘 복귀 시 실시간 Counter/History 자동 복귀
    SYSTEM OK / WARNING / ERROR 판정
    BMS History용 DB/Raw/Aggregate 구조까지 준비
    DB events 테이블 생성 및 상태 변화 감지
    /telemetry/events API, Dashboard 표시
    Event Type 색상
    30초 실시간 갱신
    날짜별 조회까지 모두 연결
    **2026-08-12**
    Event Framework
    State 변화 Event
    ✓ RS485
    ✓ MODBUS
    ✓ WiFi
    ✓ HTTP
    ✓ BMS
    Counter 증가 Event
    ✓ Solar Offline
    ✓ Charge Offline
    테스트 endpoint
    ✓ 검증 완료
    ✓ 모두 제거
    ✓ 실사용 서버 재기동 정상
    **2026-08-13** daily Summary
    daily_summary 테이블 생성 ← 지금 여기부터
    update_daily_summary() 함수 작성
    save_telemetry()의 같은 DB transaction에서 Summary 갱신
    save_event()에서 event_count 갱신
    기존 /telemetry/summary/daily의 무거운 전체조회 계산 제거
    daily_summary 한 행만 반환하도록 변경
    Dashboard에서 loadDailySummary() 다시 연결
    마지막으로 기존 날짜를 위한 rebuild_daily_summary() 작성
    DuckDNS + Caddy HTTPS, Dashboard Basic Auth, ESP32 /telemetry API Key 인증, 기존 HTTP 우회 경로 제거까지 실제 차량 데이터가 들어오는 상태에서 모두 검증됐고, Mini PC의 OFFLINE 문제도 시간 동기화 문제로 원인을 확정
v0.6.2 SVEMS https 서버 구성
v0.6.3 Vehicle Signal Interface & app 개발
    Remote Duration 장기 표시 정리
    Dashboard UI 정렬/디자인 마무리
    SVEMS Mobile App 생성
    WebView Dashboard 연결
    Basic Auth 처리
    네트워크 자동 복구
    뒤로가기 처리
    상태바/하단바 UX 정리
    앱 아이콘 적용
    Splash 0.8초
    Auth 정보 local.properties 분리
    Release 서명 APK 생성 및 설치
    **2026-08-22**
    시동 OFF → Header에서 IG2 사라짐
    IG2 ON → Header에 녹색 IG2
    시동 중/주행 중 순간적으로 튀지 않는지
    시동 OFF 후 즉시 정상 복귀하는지
    다른 통신/Display 동작에 영향 없는지
v0.6.4 WiFi Setup
    **2026-08-23**
    NVS 저장값 우선 사용
    기본 Config fallback
    System Header에서 Setup 진입
    Confirm / Cancel 팝업
    Setup AP 생성
    LCD에 SVEMS-SETUP / 192.168.4.1 안내
    웹에서 SSID/PW 저장
    자동 재부팅
    저장된 Wi-Fi로 정상 재접속
    Saved 페이지 가독성 개선
    MAIN / Remote 모두 NVS 저장값 우선 사용
    **2026-08-24**
    Secrets.h의 SSID/PW 의존성 제거
    저장값 없으면 자동 Setup Mode 진입
    SVEMS-SETUP AP 생성
    192.168.4.1 웹 설정
    모바일 친화적인 동일 HTML 사용
    Save → NVS 저장 → Saved 화면 → 재부팅
    재부팅 후 저장된 Wi-Fi로 재접속
    System Header에서 수동 Setup 진입 가능
    Confirm / Cancel 팝업 정상
    LCD에 Setup Mode 안내 화면 표시
    MAIN / Remote 모두 실제 SSID 변경 테스트 성공
v0.6.5 MAIN Uptime / Boot Count / Reset Reason 진단
    Wi-Fi Setup 완전 마무리
    HTTP Max Consecutive Dashboard 추가
    Boot Count / Reset Reason 구현
    실차 MAIN 검증
    Server DB 저장
    Dashboard 표시
    Remote MAIN SYS DTL(4) 표시
    Remote Battery DTL(2)에 Runtime(사용가능 시간) 표시 추가
v0.7.0 Vehicle Battery Charge Control Framework
    1. Pins.h 반영
    2. VehicleBattery 데이터 구조 추가
    3. VehicleVoltageService 뼈대
    4. ChargeRelayDriver
    5. ChargeControlService
    6. Telemetry / Remote / Dashboard 표시
    7. 부품 도착 후 실제 ADC 보정 + 릴레이 동작 테스트
    **2026-08-28**
    GPIO1 차량 배터리 ADC 정의
    GPIO41 Reverse Charge Enable 정의
    VehicleVoltageService
    ChargeRelayDriver
    ChargeControlService
    IG2 ON → 충전 Enable OFF
    IG2 OFF → 충전 Enable ON
    vehicle.voltage
    vehicle.reverseChargeEnabled
    텔레메트리 JSON까지 정상 확인
    **2026-08-29**
    실차 MAIN → 아직 구형 펌웨어라 unknown
    Test MAIN → main-test
    서버 latest 메모리 분리 정상
    telemetry DB 저장 분리 정상
    daily_summary 복합키 (date, device_id) 정상
    Events / state / counter도 device별 분리
    History raw / aggregate 조회 정상
    Dashboard 10M / 1H / 6H / 24H 그래프 정상
    Remote Main / TestMain 선택 및 NVS 저장 정상
    불필요한 DB/Latest 디버그 로그 정리
    서버 재부팅 후 정상 가동 확인
    1. do_POST()에서 save_telemetry(data) 호출 누락
   → latest는 정상인데 DB 적재 중단

    2. load_telemetry_history()에서
    device_id 조건을 WHERE 조립 후 추가
    → SQL placeholder 3개 / parameter 4개
    → History HTTP 500
v0.7.1 Reverse Charge routine
    * Normal Mode
    WaitAfterIg2Off          ✅
    Idle                     ✅
    LowVoltageConfirm        ✅
    Charging 시작            ✅
    GPIO41 ON                ✅
    최소 충전시간            ✅
    Resting                  ✅
    GPIO41 OFF               ✅
    Rest 후 전압 판정         ✅
    IG2 ON 중 충전 시작 차단  ✅
    Charging 중 IG2 ON 차단   ✅
    Telemetry 연동            ✅
    Soft Mode 진입                    ✅
    WaitAfterIg2Off                  ✅
    12.00V → 충전 안 함              ✅
    11.70V → LowVoltageConfirm        ✅
    3초 확인                          ✅
    Emergency Charging 시작          ✅
    GPIO41 ON                        ✅
    10초 최소 충전                    ✅
    GPIO41 OFF                       ✅
    Resting                          ✅
    12.70V → Idle                    ✅
    충전 완료 후 Soft 유지           ✅
    Telemetry ON/OFF 일치            ✅
    Safety = None                    ✅
    * Soft Mode
    12.0V에서 충전 억제                 ✅
    11.8V 이하 Emergency 진입           ✅
    LowVoltageConfirm                  ✅
    1차 Charging                       ✅
    Resting                            ✅
    Rest 후 12.2V → 재충전              ✅
    재충전 시 Confirm 생략              ✅
    2차 Charging                       ✅
    Rest 후 12.7V → Idle                ✅
    전체 과정 Soft 유지                 ✅
    GPIO41 / Telemetry 일치             ✅
    *Hard Mode
    Charging
    ↓
    14.5V 감지
    ↓
    Charge OFF          ✅
    GPIO41 OFF          ✅
    SafetyStop          ✅
    OverVoltage 기록    ✅
    12.7V 정상복귀
    ↓
    자동 재충전 금지    ✅
    SafetyStop 유지     ✅
    Hard 강제 시작                    ✅
    시간 만료 후 Normal 복귀          ✅
    manualStop → 즉시 OFF            ✅
    IG2 ON → 즉시 OFF + Normal       ✅
    OverVoltage → 즉시 OFF           ✅
    OverVoltage → SafetyStop         ✅
    Hard → Normal 전환               ✅
    정상전압 복귀 후 재시작 금지      ✅
    * InvalidVoltage test
    InvalidVoltage 감지             ✅
    즉시 SafetyStop                 ✅
    SafetyReason=InvalidVoltage      ✅
    출력 OFF 유지                    ✅
    정상전압 복귀 즉시 재시작 안 함  ✅
    정상전압 2초 확인                ✅
    Safety 해제                     ✅
    WaitAfterIg2Off 복귀            ✅
    5초 대기 후 Idle                ✅
    Normal 기본 사이클, IG2 개입, 재충전
    Soft 기본/재충전/비상 충전
    Hard 시작/수동정지/시간종료/IG2 차단
    InvalidVoltage 감지 및 자동복구
    OverVoltage 감지 및 latch
    Hard 중 Invalid/OverVoltage 차단
    Safety와 IG2 동시 조건 우선순위
    SafetyStop 중 Hard 재요청 거부
    InvalidVoltage 복구 후 Hard 재허용
    Dashboard → Server POST 정상
    **2026-08-31**
    Server 1회 명령 저장/소비 정상
    Caddy GET 경로 수정 완료
    Test MAIN CommandWorker 수신 정상
    JSON 파싱 정상
    Pending char[256] 전달 정상
    Scheduler에서 명령 소비 정상
    SafetyStop 상태에서 Soft/Hard 명령 거부 정상
    Solar/Touch도 구조 변경 후 거의 정상
    Dashboard UI 정책 정리 완료
    실차 구형 MAIN 호환 처리 완료
    Test MAIN 신형 Reverse Charge telemetry 정상
    Dashboard → Server → Caddy → MAIN 명령 경로 정상
    CommandWorker 분리 완료
    Pending command 전달 구조 안정화
    SafetyStop에서 명령 거부 정책 정상
    Solar / Touch 영향 거의 해소
v0.7.2 Device Configuration
    DeviceConfiguration 구조체 완료
    Expected Count 동적 계산 완료
    Online Count도 설정 장치만 계산
    BMS=false 임시 테스트
    → Remote 3/3 확인 완료
    [Device Configuration]
    - DeviceConfiguration 구조 추가
    - MPPT / BMS / SHT40 / RTC 기대 장비 설정
    - Expected count 동적 계산
    - Online count도 설정값 기준으로 계산

    [NVS]
    - device_cfg namespace 사용
    - 설정 Save / Load 완료
    - 재부팅 후 설정 유지 확인

    [MAIN Device Config UI]
    SYSTEM → SET
        ↓
    DEVICE CONFIG

    - WIFI SETUP
    - [*] MPPT
    - [ ] BMS
    - [*] SHT40
    - [*] RTC
    - SAVE / CANCEL

    - 체크박스 부분 갱신
    - 전체 화면 깜빡임 제거
    - CANCEL = 편집값 폐기
    - SAVE = NVS 저장 + Runtime 적용
    - WIFI SETUP Cancel = Device Config 복귀
    - WIFI SETUP OK = 기존 WiFi Setup 안내 화면

    [DEV 상태]
    Expected device Offline 시 DEV

    BMS ON + BMS Offline
    → MAIN   3/4 + DEV
    → Remote 3/4 + DEV

    BMS OFF
    → MAIN   3/3 + OK
    → Remote 3/3 + OK
    IG2
    NET
    485   = TX는 하지만 RX byte가 연속으로 없음
    MOD   = RX는 있지만 Modbus frame 오류
    DEV   = 설정된 장비 중 Offline 장비 존재
    OK
    **2026-09-02 : Config-aware Device Initialization
v0.7.3 LCD Brightness Control
    Display Brightness Control
    MAIN: 완료
    정상 밝기
    5분 무입력 → 5%
    5초 후 → LCD OFF
    첫 터치 Wake 전용
    이후 터치 정상 동작
v0.8.0 차량 전압 입력 회로
    100k / 22k 분압 구조 채택
    100nF RC 필터 채택
    1kΩ ADC 직렬저항 채택
    analogReadMilliVolts() 사용
    16-sample averaging 사용
    6.0~16.0V 유효범위로 status.online 판단
    현재 오차는 약 +0.04~0.06V 수준
    최종 calibration은 PCB 제작 후 실차에서 수행
v0.8.3 원격 업데이트
    Dashboard OTA 명령
    → Pi 서버 명령 전달
    → Main 안전가드 확인
    - IG2 ON 차단
    - Reverse Charge ON 차단
    - main-car 차량전압 Invalid 차단
    → 외부 HTTPS 접속
    → Root CA 검증
    → Basic Auth
    → latest.json 수신
    → Version 비교
    → Image SHA256 비교
    → 필요 시 firmware.bin 다운로드
    → File SHA256 무결성 검증
    → OTA 파티션 기록
    → 재부팅
    → PENDING_VERIFY
    → Firmware Confirmed
    → 필요 시 rollback 가능
    배포
    PlatformIO Build
    → deploy_ota.ps1
    → File SHA256 자동 계산
    → Image SHA256 자동 계산
    → latest.json 자동 생성
    → BOM 없는 UTF-8 저장
    → firmware.bin.tmp 업로드
    → latest.json.tmp 업로드
    → 업로드 성공 후 실제 파일로 교체
    Git 구조
    Git 포함
    - Certificates.h
    - deploy_ota.ps1
    - get_esp_image_sha.py
    - partitions_ota_16mb.csv
    - platformio.ini

    Git 제외
    - Secrets.h
    - .pio/
    - scripts/latest.json
v0.8.4 Add LED indicator during firmware update
v0.8.5 Relay Pin Change
v0.9.1 SVEMS Project — 2026.12.16
    - 실시간 1초 갱신 기능 구현 완료
    - HTTPS 통신 성능 개선 완료
    - 장시간 실환경 안정성 테스트 시작
    - SVEMS-Remote 갱신 주기 개선은 후속 과제로 진행

v1.0.0 : 차량 실사용 버전(첫 번째 정식 릴리스)

Architecture Status
──────────────────────────────────────

Core            ██████████ 100%
RS485           ██████████ 100%
Modbus          ██████████ 100%
EPEVER Driver   ████████░░  80%
RTC Driver      ██████████ 100%
SHT40 Driver    ██████████ 100%
DeviceManager   █████████░  90%
Scheduler       █████████░  90%
DataManager     █████████░  90%
Display Engine  ██████████ 100%
IoT             █████████░  90%
Reserve Charg   ████████░░  80%