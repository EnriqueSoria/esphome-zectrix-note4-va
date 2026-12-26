#pragma once

#include <string>

namespace esphome::note4_ui {

inline std::string catalan_clock_words(int hour, int minute) {
  if (hour < 0 || hour > 23 || minute < 0 || minute > 59)
    return "Esperant l’hora";

  static constexpr const char *units[] = {
      "", "un", "dos", "tres", "quatre", "cinc", "sis", "set", "vuit", "nou",
      "deu", "onze", "dotze", "tretze", "catorze", "quinze", "setze",
      "disset", "divuit", "dinou"};
  static constexpr const char *tens[] = {"", "", "vint", "trenta", "quaranta", "cinquanta"};

  std::string result;
  if (hour == 0) {
    result = "És mitjanit";
  } else if (hour == 1) {
    result = "És la una";
  } else {
    result = "Són les ";
    if (hour == 2)
      result += "dues";
    else if (hour < 20)
      result += units[hour];
    else if (hour == 20)
      result += "vint";
    else
      result += std::string("vint-i-") + (hour == 21 ? "una" : hour == 22 ? "dues" : "tres");
  }

  if (minute == 0)
    return hour == 0 ? result : result + " en punt";
  if (minute == 1)
    return result + " i un minut";

  result += " i ";
  if (minute < 20) {
    result += units[minute];
  } else {
    result += tens[minute / 10];
    if (minute % 10 != 0) {
      result += minute < 30 ? "-i-" : "-";
      result += units[minute % 10];
    }
  }
  return result + " minuts";
}

}  // namespace esphome::note4_ui
