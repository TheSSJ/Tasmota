#ifdef USE_ECOTRACKER

#define XDRV_98 98

void HandleEcoTrackerJson(void) {
  ResponseClear();
  XsnsCall(FUNC_JSON_APPEND);
  char *raw = ResponseData();
  if (raw[0] == ',') { raw[0] = '{'; }
  ResponseAppend_P(PSTR("}"));

  JsonParser parser(ResponseData());
  JsonParserObject meter;
  for (auto key : parser.getRootObject()) {
    if (key.isObject()) {
      meter = key.getObject();
      break;
    }
  }

  int32_t power = meter.getInt(PSTR("Power"), 0);
  int32_t p1 = meter.getInt(PSTR("36_7_0"), meter.getInt(PSTR("Watt_L1"), 0));
  int32_t p2 = meter.getInt(PSTR("56_7_0"), meter.getInt(PSTR("Watt_L2"), 0));
  int32_t p3 = meter.getInt(PSTR("76_7_0"), meter.getInt(PSTR("Watt_L3"), 0));
  uint64_t ein = (uint64_t)(strtod(meter.getStr(PSTR("E_in"), "0"), nullptr) * 1000.0 + 0.5);
  uint64_t eout = (uint64_t)(strtod(meter.getStr(PSTR("E_out"), "0"), nullptr) * 1000.0 + 0.5);

  char json[280];
  snprintf_P(json, sizeof(json),
    PSTR("{\"power\":%d,\"powerPhase1\":%d,\"powerPhase2\":%d,\"powerPhase3\":%d,"
         "\"energyCounterIn\":%llu,\"energyCounterInT1\":%llu,\"energyCounterInT2\":0,"
         "\"energyCounterOut\":%llu,\"timestamp\":%u}"),
    power, p1, p2, p3, ein, ein, eout, Rtc.utc_time);

  Webserver->send(200, PSTR("application/json"), json);
}

void HandleEcoTrackerStatus(void) {
  char json[160];
  snprintf_P(json, sizeof(json),
    PSTR("{\"status\":\"ok\",\"wifiRssi\":%d,\"ip\":\"%s\",\"uptime\":%u}"),
    WiFi.RSSI(), WiFi.localIP().toString().c_str(), TasmotaGlobal.uptime);
  Webserver->send(200, PSTR("application/json"), json);
}

void HandleEcoTrackerInfo(void) {
  char json[160];
  snprintf_P(json, sizeof(json),
    PSTR("{\"deviceType\":\"ecotracker\",\"deviceId\":\"%s\",\"firmwareVersion\":\"1.0.0\"}"),
    NetworkUniqueId().c_str());
  Webserver->send(200, PSTR("application/json"), json);
}

void EcoTrackerMdns(bool connected) {
  static bool registered = false;
  if (!connected) {
    registered = false;
    return;
  }
  if (registered) { return; }
  MDNS.addService("everhome", "tcp", 80);
  MDNS.addServiceTxt("everhome", "tcp", "DEVICE_TYPE", "ecotracker");
  MDNS.addServiceTxt("everhome", "tcp", "DEVICE_ID", NetworkUniqueId().c_str());
  registered = true;
}

bool Xdrv98(uint32_t function) {
  switch (function) {
    case FUNC_WEB_ADD_HANDLER:
      Webserver->on(PSTR("/v1/json"), HandleEcoTrackerJson);
      Webserver->on(PSTR("/v1/json/"), HandleEcoTrackerJson);
      Webserver->on(PSTR("/v1/status"), HandleEcoTrackerStatus);
      Webserver->on(PSTR("/v1/info"), HandleEcoTrackerInfo);
      break;
    case FUNC_NETWORK_UP:
      EcoTrackerMdns(true);
      break;
    case FUNC_NETWORK_DOWN:
      EcoTrackerMdns(false);
      break;
  }
  return false;
}

#endif  // USE_ECOTRACKER
