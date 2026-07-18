#include "message_builders.h"

#include "defs.h"
#include "tb_utils.h"

#include "car_server.pb.h"
#include "universal_message.pb.h"

namespace TeslaBLE {

// Forward declarations of builder functions
static int build_charging_set_limit(CarServer_VehicleAction &action, const void *data);
static int build_charging_start_stop(CarServer_VehicleAction &action, const void *data);
static int build_set_charging_amps(CarServer_VehicleAction &action, const void *data);
static int build_charge_port_door_open(CarServer_VehicleAction &action, const void *data);
static int build_charge_port_door_close(CarServer_VehicleAction &action, const void *data);
static int build_scheduled_charging(CarServer_VehicleAction &action, const void *data);
static int build_hvac_auto_action(CarServer_VehicleAction &action, const void *data);
static int build_hvac_steering_wheel_heater(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_flash_lights(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_honk_horn(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_set_sentry_mode(CarServer_VehicleAction &action, const void *data);
static int build_media_play_action(CarServer_VehicleAction &action, const void *data);
static int build_media_next_favorite(CarServer_VehicleAction &action, const void *data);
static int build_media_previous_favorite(CarServer_VehicleAction &action, const void *data);
static int build_media_next_track(CarServer_VehicleAction &action, const void *data);
static int build_media_previous_track(CarServer_VehicleAction &action, const void *data);
static int build_ping_action(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_window_action(CarServer_VehicleAction &action, const void *data);
static int build_hvac_set_preconditioning_max(CarServer_VehicleAction &action, const void *data);
static int build_hvac_temperature_adjustment(CarServer_VehicleAction &action, const void *data);
static int build_hvac_climate_keeper(CarServer_VehicleAction &action, const void *data);
static int build_hvac_bioweapon_mode(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_schedule_software_update(CarServer_VehicleAction &action, const void *data);
static int build_set_cabin_overheat_protection(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_cancel_software_update(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_reset_valet_pin(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_reset_pin_to_drive(CarServer_VehicleAction &action, const void *data);
static int build_driving_clear_speed_limit_pin_admin(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_reset_pin_to_drive_admin(CarServer_VehicleAction &action, const void *data);
static int build_hvac_seat_heater(CarServer_VehicleAction &action, const void *data);
static int build_hvac_seat_cooler(CarServer_VehicleAction &action, const void *data);
static int build_auto_seat_climate(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_sunroof(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_trigger_homelink(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_set_valet_mode(CarServer_VehicleAction &action, const void *data);
static int build_vehicle_control_set_pin_to_drive(CarServer_VehicleAction &action, const void *data);
static int build_driving_set_speed_limit(CarServer_VehicleAction &action, const void *data);
static int build_driving_speed_limit(CarServer_VehicleAction &action, const void *data);
static int build_driving_clear_speed_limit_pin(CarServer_VehicleAction &action, const void *data);
static int build_parental_controls(CarServer_VehicleAction &action, const void *data);
static int build_parental_controls_enable_settings(CarServer_VehicleAction &action, const void *data);
static int build_parental_controls_set_speed_limit(CarServer_VehicleAction &action, const void *data);
static int build_parental_controls_clear_pin(CarServer_VehicleAction &action, const void *data);
static int build_parental_controls_clear_pin_admin(CarServer_VehicleAction &action, const void *data);

namespace {
template<typename T> const T *require_data(const void *data, const char *message) {
  if (!data) {
    LOG_ERROR("%s", message);
    return nullptr;
  }
  return static_cast<const T *>(data);
}
}  // namespace

const std::unordered_map<pb_size_t, VehicleActionBuilder::BuilderFunction> &VehicleActionBuilder::get_builders() {
  static const std::unordered_map<pb_size_t, BuilderFunction> BUILDERS = {
      {CarServer_VehicleAction_chargingSetLimitAction_tag, build_charging_set_limit},
      {CarServer_VehicleAction_chargingStartStopAction_tag, build_charging_start_stop},
      {CarServer_VehicleAction_setChargingAmpsAction_tag, build_set_charging_amps},
      {CarServer_VehicleAction_chargePortDoorOpen_tag, build_charge_port_door_open},
      {CarServer_VehicleAction_chargePortDoorClose_tag, build_charge_port_door_close},
      {CarServer_VehicleAction_scheduledChargingAction_tag, build_scheduled_charging},
      {CarServer_VehicleAction_hvacAutoAction_tag, build_hvac_auto_action},
      {CarServer_VehicleAction_hvacSteeringWheelHeaterAction_tag, build_hvac_steering_wheel_heater},
      {CarServer_VehicleAction_vehicleControlFlashLightsAction_tag, build_vehicle_control_flash_lights},
      {CarServer_VehicleAction_vehicleControlHonkHornAction_tag, build_vehicle_control_honk_horn},
      {CarServer_VehicleAction_vehicleControlSetSentryModeAction_tag, build_vehicle_control_set_sentry_mode},
      {CarServer_VehicleAction_vehicleControlCancelSoftwareUpdateAction_tag,
       build_vehicle_control_cancel_software_update},
      {CarServer_VehicleAction_vehicleControlResetValetPinAction_tag, build_vehicle_control_reset_valet_pin},
      {CarServer_VehicleAction_vehicleControlResetPinToDriveAction_tag, build_vehicle_control_reset_pin_to_drive},
      {CarServer_VehicleAction_drivingClearSpeedLimitPinAdminAction_tag, build_driving_clear_speed_limit_pin_admin},
      {CarServer_VehicleAction_vehicleControlResetPinToDriveAdminAction_tag,
       build_vehicle_control_reset_pin_to_drive_admin},
      {CarServer_VehicleAction_mediaPlayAction_tag, build_media_play_action},
      {CarServer_VehicleAction_mediaNextFavorite_tag, build_media_next_favorite},
      {CarServer_VehicleAction_mediaPreviousFavorite_tag, build_media_previous_favorite},
      {CarServer_VehicleAction_mediaNextTrack_tag, build_media_next_track},
      {CarServer_VehicleAction_mediaPreviousTrack_tag, build_media_previous_track},
      {CarServer_VehicleAction_ping_tag, build_ping_action},
      {CarServer_VehicleAction_vehicleControlWindowAction_tag, build_vehicle_control_window_action},
      {CarServer_VehicleAction_hvacSetPreconditioningMaxAction_tag, build_hvac_set_preconditioning_max},
      {CarServer_VehicleAction_hvacTemperatureAdjustmentAction_tag, build_hvac_temperature_adjustment},
      {CarServer_VehicleAction_hvacClimateKeeperAction_tag, build_hvac_climate_keeper},
      {CarServer_VehicleAction_hvacBioweaponModeAction_tag, build_hvac_bioweapon_mode},
      {CarServer_VehicleAction_vehicleControlScheduleSoftwareUpdateAction_tag,
       build_vehicle_control_schedule_software_update},
      {CarServer_VehicleAction_setCabinOverheatProtectionAction_tag, build_set_cabin_overheat_protection},
      {CarServer_VehicleAction_hvacSeatHeaterActions_tag, build_hvac_seat_heater},
      {CarServer_VehicleAction_hvacSeatCoolerActions_tag, build_hvac_seat_cooler},
      {CarServer_VehicleAction_autoSeatClimateAction_tag, build_auto_seat_climate},
      {CarServer_VehicleAction_vehicleControlSunroofOpenCloseAction_tag, build_vehicle_control_sunroof},
      {CarServer_VehicleAction_vehicleControlTriggerHomelinkAction_tag, build_vehicle_control_trigger_homelink},
      {CarServer_VehicleAction_vehicleControlSetValetModeAction_tag, build_vehicle_control_set_valet_mode},
      {CarServer_VehicleAction_vehicleControlSetPinToDriveAction_tag, build_vehicle_control_set_pin_to_drive},
      {CarServer_VehicleAction_drivingSetSpeedLimitAction_tag, build_driving_set_speed_limit},
      {CarServer_VehicleAction_drivingSpeedLimitAction_tag, build_driving_speed_limit},
      {CarServer_VehicleAction_drivingClearSpeedLimitPinAction_tag, build_driving_clear_speed_limit_pin},
      {CarServer_VehicleAction_parentalControlsAction_tag, build_parental_controls},
      {CarServer_VehicleAction_parentalControlsEnableSettingsAction_tag, build_parental_controls_enable_settings},
      {CarServer_VehicleAction_parentalControlsSetSpeedLimitAction_tag, build_parental_controls_set_speed_limit},
      {CarServer_VehicleAction_parentalControlsClearPinAction_tag, build_parental_controls_clear_pin},
      {CarServer_VehicleAction_parentalControlsClearPinAdminAction_tag, build_parental_controls_clear_pin_admin}};
  return BUILDERS;
}

// Builder implementations
int VehicleActionBuilder::build_charging_set_limit(CarServer_VehicleAction &action, const void *data) {
  const int32_t *percent_ptr = require_data<int32_t>(data, "Charging set limit action requires int32_t data");
  if (!percent_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  int32_t percent = *percent_ptr;
  if (!ParameterValidator::is_valid_charging_limit(percent)) {
    LOG_ERROR("Invalid charging limit percentage: %d (must be 50-100)", percent);
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.chargingSetLimitAction = CarServer_ChargingSetLimitAction_init_default;
  action.vehicle_action_msg.chargingSetLimitAction.percent = percent;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_charging_start_stop(CarServer_VehicleAction &action, const void *data) {
  const bool *start_ptr = require_data<bool>(data, "Charging start/stop action requires boolean data");
  if (!start_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  bool start = *start_ptr;
  action.vehicle_action_msg.chargingStartStopAction = CarServer_ChargingStartStopAction_init_default;

  if (start) {
    action.vehicle_action_msg.chargingStartStopAction.which_charging_action =
        CarServer_ChargingStartStopAction_start_tag;
    action.vehicle_action_msg.chargingStartStopAction.charging_action.start = CarServer_Void_init_default;
  } else {
    action.vehicle_action_msg.chargingStartStopAction.which_charging_action =
        CarServer_ChargingStartStopAction_stop_tag;
    action.vehicle_action_msg.chargingStartStopAction.charging_action.stop = CarServer_Void_init_default;
  }

  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_set_charging_amps(CarServer_VehicleAction &action, const void *data) {
  const int32_t *amps_ptr = require_data<int32_t>(data, "Set charging amps action requires int32_t data");
  if (!amps_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  int32_t amps = *amps_ptr;
  LOG_DEBUG("Charging amps received: %d", amps);
  if (!ParameterValidator::is_valid_charging_amps(amps)) {
    LOG_ERROR("Invalid charging amps value: %d (must be 0-80)", amps);
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.setChargingAmpsAction = CarServer_SetChargingAmpsAction_init_default;
  action.vehicle_action_msg.setChargingAmpsAction.charging_amps = amps;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_charge_port_door_open(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.chargePortDoorOpen = CarServer_ChargePortDoorOpen_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_charge_port_door_close(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.chargePortDoorClose = CarServer_ChargePortDoorClose_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_scheduled_charging(CarServer_VehicleAction &action, const void *data) {
  const CarServer_ScheduledChargingAction *sched_data = require_data<CarServer_ScheduledChargingAction>(
      data, "Scheduled charging action requires CarServer_ScheduledChargingAction data");
  if (!sched_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.scheduledChargingAction = *sched_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_hvac_auto_action(CarServer_VehicleAction &action, const void *data) {
  const bool *is_on_ptr = require_data<bool>(data, "HVAC auto action requires boolean data");
  if (!is_on_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  bool is_on = *is_on_ptr;
  action.vehicle_action_msg.hvacAutoAction = CarServer_HvacAutoAction_init_default;
  action.vehicle_action_msg.hvacAutoAction.power_on = is_on;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_hvac_steering_wheel_heater(CarServer_VehicleAction &action, const void *data) {
  const bool *is_on_ptr = require_data<bool>(data, "HVAC steering wheel heater action requires boolean data");
  if (!is_on_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  bool is_on = *is_on_ptr;
  action.vehicle_action_msg.hvacSteeringWheelHeaterAction = CarServer_HvacSteeringWheelHeaterAction_init_default;
  action.vehicle_action_msg.hvacSteeringWheelHeaterAction.power_on = is_on;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_flash_lights(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.vehicleControlFlashLightsAction = CarServer_VehicleControlFlashLightsAction_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_honk_horn(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.vehicleControlHonkHornAction = CarServer_VehicleControlHonkHornAction_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_set_sentry_mode(CarServer_VehicleAction &action, const void *data) {
  const bool *is_on_ptr = require_data<bool>(data, "Vehicle control set sentry mode action requires boolean data");
  if (!is_on_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  bool is_on = *is_on_ptr;
  action.vehicle_action_msg.vehicleControlSetSentryModeAction =
      CarServer_VehicleControlSetSentryModeAction_init_default;
  action.vehicle_action_msg.vehicleControlSetSentryModeAction.on = is_on;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_cancel_software_update(CarServer_VehicleAction &action,
                                                                       const void *data) {
  action.vehicle_action_msg.vehicleControlCancelSoftwareUpdateAction =
      CarServer_VehicleControlCancelSoftwareUpdateAction_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_reset_valet_pin(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.vehicleControlResetValetPinAction =
      CarServer_VehicleControlResetValetPinAction_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_reset_pin_to_drive(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.vehicleControlResetPinToDriveAction =
      CarServer_VehicleControlResetPinToDriveAction_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_driving_clear_speed_limit_pin_admin(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.drivingClearSpeedLimitPinAdminAction =
      CarServer_DrivingClearSpeedLimitPinAdminAction_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_reset_pin_to_drive_admin(CarServer_VehicleAction &action,
                                                                         const void *data) {
  action.vehicle_action_msg.vehicleControlResetPinToDriveAdminAction =
      CarServer_VehicleControlResetPinToDriveAdminAction_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_media_play_action(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.mediaPlayAction = CarServer_MediaPlayAction_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_media_next_favorite(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.mediaNextFavorite = CarServer_MediaNextFavorite_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_media_previous_favorite(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.mediaPreviousFavorite = CarServer_MediaPreviousFavorite_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_media_next_track(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.mediaNextTrack = CarServer_MediaNextTrack_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_media_previous_track(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.mediaPreviousTrack = CarServer_MediaPreviousTrack_init_default;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_ping_action(CarServer_VehicleAction &action, const void *data) {
  const int32_t *ping_value_ptr = require_data<int32_t>(data, "Ping action requires int32_t data");
  if (!ping_value_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  int32_t ping_value = *ping_value_ptr;
  action.vehicle_action_msg.ping = CarServer_Ping_init_default;
  action.vehicle_action_msg.ping.ping_id = ping_value;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_window_action(CarServer_VehicleAction &action, const void *data) {
  const int32_t *window_action_ptr =
      require_data<int32_t>(data, "Vehicle control window action requires int32_t data (0=vent, 1=close)");
  if (!window_action_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  int32_t window_action = *window_action_ptr;
  action.vehicle_action_msg.vehicleControlWindowAction = CarServer_VehicleControlWindowAction_init_default;

  if (window_action == 0) {
    // Vent windows
    action.vehicle_action_msg.vehicleControlWindowAction.which_action = CarServer_VehicleControlWindowAction_vent_tag;
    action.vehicle_action_msg.vehicleControlWindowAction.action.vent = CarServer_Void_init_default;
  } else {
    // Close windows
    action.vehicle_action_msg.vehicleControlWindowAction.which_action = CarServer_VehicleControlWindowAction_close_tag;
    action.vehicle_action_msg.vehicleControlWindowAction.action.close = CarServer_Void_init_default;
  }

  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_hvac_set_preconditioning_max(CarServer_VehicleAction &action, const void *data) {
  const bool *is_on_ptr = require_data<bool>(data, "HVAC set preconditioning max action requires boolean data");
  if (!is_on_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  bool is_on = *is_on_ptr;
  action.vehicle_action_msg.hvacSetPreconditioningMaxAction = CarServer_HvacSetPreconditioningMaxAction_init_default;
  action.vehicle_action_msg.hvacSetPreconditioningMaxAction.on = is_on;
  action.vehicle_action_msg.hvacSetPreconditioningMaxAction.manual_override = true;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_hvac_temperature_adjustment(CarServer_VehicleAction &action, const void *data) {
  const float *temp_celsius_ptr = require_data<float>(data, "HVAC temperature adjustment action requires float data");
  if (!temp_celsius_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  float temp_celsius = *temp_celsius_ptr;

  // Validate temperature is within reasonable range (15-28°C like the UI)
  if (temp_celsius < 15.0f || temp_celsius > 28.0f) {
    LOG_WARNING("Temperature %.1f°C outside normal range (15-28°C)", temp_celsius);
  }

  action.vehicle_action_msg.hvacTemperatureAdjustmentAction = CarServer_HvacTemperatureAdjustmentAction_init_default;
  // Set driver and passenger to same temperature for now
  action.vehicle_action_msg.hvacTemperatureAdjustmentAction.driver_temp_celsius = temp_celsius;
  action.vehicle_action_msg.hvacTemperatureAdjustmentAction.passenger_temp_celsius = temp_celsius;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_hvac_climate_keeper(CarServer_VehicleAction &action, const void *data) {
  const int *mode_ptr = require_data<int>(data, "HVAC climate keeper action requires int data");
  if (!mode_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  int mode = *mode_ptr;
  action.vehicle_action_msg.hvacClimateKeeperAction = CarServer_HvacClimateKeeperAction_init_default;
  action.vehicle_action_msg.hvacClimateKeeperAction.ClimateKeeperAction =
      static_cast<CarServer_HvacClimateKeeperAction_ClimateKeeperAction_E>(mode);
  action.vehicle_action_msg.hvacClimateKeeperAction.manual_override = true;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_hvac_bioweapon_mode(CarServer_VehicleAction &action, const void *data) {
  const bool *is_on_ptr = require_data<bool>(data, "HVAC bioweapon mode action requires boolean data");
  if (!is_on_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  bool is_on = *is_on_ptr;
  action.vehicle_action_msg.hvacBioweaponModeAction = CarServer_HvacBioweaponModeAction_init_default;
  action.vehicle_action_msg.hvacBioweaponModeAction.on = is_on;
  action.vehicle_action_msg.hvacBioweaponModeAction.manual_override = true;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_schedule_software_update(CarServer_VehicleAction &action,
                                                                         const void *data) {
  const int32_t *offset_sec_ptr = require_data<int32_t>(data, "Schedule software update action requires int32_t data");
  if (!offset_sec_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  int32_t offset_sec = *offset_sec_ptr;
  action.vehicle_action_msg.vehicleControlScheduleSoftwareUpdateAction =
      CarServer_VehicleControlScheduleSoftwareUpdateAction_init_default;
  action.vehicle_action_msg.vehicleControlScheduleSoftwareUpdateAction.offset_sec = offset_sec;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_set_cabin_overheat_protection(CarServer_VehicleAction &action, const void *data) {
  const CarServer_SetCabinOverheatProtectionAction *cop_data = require_data<CarServer_SetCabinOverheatProtectionAction>(
      data, "Set cabin overheat protection action requires data");
  if (!cop_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.setCabinOverheatProtectionAction = *cop_data;
  return TeslaBLE_Status_E_OK;
}

// --- Seat comfort ---

int VehicleActionBuilder::build_hvac_seat_heater(CarServer_VehicleAction &action, const void *data) {
  const CarServer_HvacSeatHeaterActions *seat_data = require_data<CarServer_HvacSeatHeaterActions>(
      data, "Seat heater action requires CarServer_HvacSeatHeaterActions data");
  if (!seat_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.hvacSeatHeaterActions = *seat_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_hvac_seat_cooler(CarServer_VehicleAction &action, const void *data) {
  const CarServer_HvacSeatCoolerActions *seat_data = require_data<CarServer_HvacSeatCoolerActions>(
      data, "Seat cooler action requires CarServer_HvacSeatCoolerActions data");
  if (!seat_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.hvacSeatCoolerActions = *seat_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_auto_seat_climate(CarServer_VehicleAction &action, const void *data) {
  const CarServer_AutoSeatClimateAction *seat_data = require_data<CarServer_AutoSeatClimateAction>(
      data, "Auto seat climate action requires CarServer_AutoSeatClimateAction data");
  if (!seat_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.autoSeatClimateAction = *seat_data;
  return TeslaBLE_Status_E_OK;
}

// --- Openings & Homelink ---

int VehicleActionBuilder::build_vehicle_control_sunroof(CarServer_VehicleAction &action, const void *data) {
  const int32_t *sunroof_action_ptr =
      require_data<int32_t>(data, "Sunroof action requires int32_t data (0=vent, 1=close, 2=open)");
  if (!sunroof_action_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.vehicleControlSunroofOpenCloseAction =
      CarServer_VehicleControlSunroofOpenCloseAction_init_default;

  switch (*sunroof_action_ptr) {
    case 0:
      action.vehicle_action_msg.vehicleControlSunroofOpenCloseAction.which_action =
          CarServer_VehicleControlSunroofOpenCloseAction_vent_tag;
      action.vehicle_action_msg.vehicleControlSunroofOpenCloseAction.action.vent = CarServer_Void_init_default;
      break;
    case 1:
      action.vehicle_action_msg.vehicleControlSunroofOpenCloseAction.which_action =
          CarServer_VehicleControlSunroofOpenCloseAction_close_tag;
      action.vehicle_action_msg.vehicleControlSunroofOpenCloseAction.action.close = CarServer_Void_init_default;
      break;
    case 2:
      action.vehicle_action_msg.vehicleControlSunroofOpenCloseAction.which_action =
          CarServer_VehicleControlSunroofOpenCloseAction_open_tag;
      action.vehicle_action_msg.vehicleControlSunroofOpenCloseAction.action.open = CarServer_Void_init_default;
      break;
    default:
      LOG_ERROR("Invalid sunroof action: %d (must be 0=vent, 1=close, 2=open)", *sunroof_action_ptr);
      return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_trigger_homelink(CarServer_VehicleAction &action, const void *data) {
  const CarServer_VehicleControlTriggerHomelinkAction *homelink_data =
      require_data<CarServer_VehicleControlTriggerHomelinkAction>(
          data, "Homelink action requires CarServer_VehicleControlTriggerHomelinkAction data");
  if (!homelink_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.vehicleControlTriggerHomelinkAction = *homelink_data;
  return TeslaBLE_Status_E_OK;
}

// --- Valet & driving speed limits ---

int VehicleActionBuilder::build_vehicle_control_set_valet_mode(CarServer_VehicleAction &action, const void *data) {
  const CarServer_VehicleControlSetValetModeAction *valet_data =
      require_data<CarServer_VehicleControlSetValetModeAction>(
          data, "Valet mode action requires CarServer_VehicleControlSetValetModeAction data");
  if (!valet_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.vehicleControlSetValetModeAction = *valet_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_vehicle_control_set_pin_to_drive(CarServer_VehicleAction &action, const void *data) {
  const CarServer_VehicleControlSetPinToDriveAction *pin_data =
      require_data<CarServer_VehicleControlSetPinToDriveAction>(
          data, "PIN to drive action requires CarServer_VehicleControlSetPinToDriveAction data");
  if (!pin_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.vehicleControlSetPinToDriveAction = *pin_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_driving_set_speed_limit(CarServer_VehicleAction &action, const void *data) {
  const double *limit_mph_ptr = require_data<double>(data, "Set speed limit action requires double data (mph)");
  if (!limit_mph_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.drivingSetSpeedLimitAction = CarServer_DrivingSetSpeedLimitAction_init_default;
  action.vehicle_action_msg.drivingSetSpeedLimitAction.limit_mph = *limit_mph_ptr;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_driving_speed_limit(CarServer_VehicleAction &action, const void *data) {
  const CarServer_DrivingSpeedLimitAction *speed_data = require_data<CarServer_DrivingSpeedLimitAction>(
      data, "Speed limit activate action requires CarServer_DrivingSpeedLimitAction data");
  if (!speed_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.drivingSpeedLimitAction = *speed_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_driving_clear_speed_limit_pin(CarServer_VehicleAction &action, const void *data) {
  const CarServer_DrivingClearSpeedLimitPinAction *pin_data = require_data<CarServer_DrivingClearSpeedLimitPinAction>(
      data, "Clear speed limit PIN action requires CarServer_DrivingClearSpeedLimitPinAction data");
  if (!pin_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.drivingClearSpeedLimitPinAction = *pin_data;
  return TeslaBLE_Status_E_OK;
}

// --- Parental controls ---

int VehicleActionBuilder::build_parental_controls(CarServer_VehicleAction &action, const void *data) {
  const CarServer_ParentalControlsAction *pc_data = require_data<CarServer_ParentalControlsAction>(
      data, "Parental controls action requires CarServer_ParentalControlsAction data");
  if (!pc_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.parentalControlsAction = *pc_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_parental_controls_enable_settings(CarServer_VehicleAction &action, const void *data) {
  const CarServer_ParentalControlsEnableSettingsAction *settings_data =
      require_data<CarServer_ParentalControlsEnableSettingsAction>(
          data, "Parental controls settings action requires CarServer_ParentalControlsEnableSettingsAction data");
  if (!settings_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.parentalControlsEnableSettingsAction = *settings_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_parental_controls_set_speed_limit(CarServer_VehicleAction &action, const void *data) {
  const double *limit_mph_ptr =
      require_data<double>(data, "Parental controls set speed limit action requires double data (mph)");
  if (!limit_mph_ptr) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.parentalControlsSetSpeedLimitAction =
      CarServer_ParentalControlsSetSpeedLimitAction_init_default;
  action.vehicle_action_msg.parentalControlsSetSpeedLimitAction.limit_mph = *limit_mph_ptr;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_parental_controls_clear_pin(CarServer_VehicleAction &action, const void *data) {
  const CarServer_ParentalControlsClearPinAction *pin_data = require_data<CarServer_ParentalControlsClearPinAction>(
      data, "Parental controls clear PIN action requires CarServer_ParentalControlsClearPinAction data");
  if (!pin_data) {
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }

  action.vehicle_action_msg.parentalControlsClearPinAction = *pin_data;
  return TeslaBLE_Status_E_OK;
}

int VehicleActionBuilder::build_parental_controls_clear_pin_admin(CarServer_VehicleAction &action, const void *data) {
  action.vehicle_action_msg.parentalControlsClearPinAdminAction =
      CarServer_ParentalControlsClearPinAdminAction_init_default;
  return TeslaBLE_Status_E_OK;
}

// Helper functions
int VehicleActionBuilder::validate_input_parameters(const pb_byte_t *output_buffer, const size_t *output_length) {
  if (!output_buffer || !output_length) {
    LOG_ERROR("Invalid parameters: output_buffer and output_length cannot be null");
    return TeslaBLE_Status_E_ERROR_INVALID_PARAMS;
  }
  return TeslaBLE_Status_E_OK;
}

// Parameter validation implementations
bool ParameterValidator::is_valid_charging_limit(int32_t percent) { return percent >= 50 && percent <= 100; }

bool ParameterValidator::is_valid_charging_amps(int32_t amps) {
  return amps >= 0 && amps <= 80;  // Allow 0 to stop charging
}

bool ParameterValidator::is_valid_ping_value(int32_t ping_value) {
  return ping_value >= 0;  // Any non-negative value should be valid
}

bool ParameterValidator::is_valid_vin(const char *vin) {
  if (!vin) {
    return false;
  }

  size_t len = 0;
  while (len < 17 && vin[len] != '\0') {
    ++len;
  }

  return len == 17 && vin[len] == '\0';  // Standard VIN length
}

bool ParameterValidator::is_valid_connection_id(const pb_byte_t *connection_id) {
  if (!connection_id) {
    return false;
  }

  for (size_t i = 0; i < 16; ++i) {
    if (connection_id[i] != 0) {
      return true;
    }
  }

  return false;
}

}  // namespace TeslaBLE
