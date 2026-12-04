#include "Posture_AccEETask.h"
#include "../ForceRLController.h"

void Posture_AccEETask::configure(const mc_rtc::Configuration & config)
{
}

void Posture_AccEETask::start(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.utils_.start_rl_state(ctl, "Posture_AccEETask");
  ctl.initializeState(false, FORCE_TASK, false);
  // ctl.wrenchTask_LFoot->targetTorque(ctl.wrenchTorqueTarget);
  // ctl.wrenchTask_RFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.accEETask_RFoot->refAccel(ctl.accEETask_RFoot_target);
  ctl.accEETask_LFoot->refAccel(ctl.accEETask_LFoot_target);
  ctl.FDTask->refAccel(ctl.refJointAccel);
  ctl.FDTask->weight(1.0);
  ctl.solver().addTask(ctl.FDTask);
  ctl.solver().addTask(ctl.accEETask_RFoot);
  ctl.solver().addTask(ctl.accEETask_LFoot);
  mc_rtc::log::info("Posture_AccEETask state started");
}

bool Posture_AccEETask::run(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.utils_.run_rl_state(ctl, "Posture_AccEETask");
  ctl.tasksComputation(ctl.q_zero_vector);
  // ctl.wrenchTask_LFoot->targetTorque(ctl.wrenchTorqueTarget);
  // ctl.wrenchTask_RFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.accEETask_RFoot->refAccel(ctl.accEETask_RFoot_target);
  ctl.accEETask_LFoot->refAccel(ctl.accEETask_LFoot_target);
  ctl.FDTask->refAccel(ctl.refJointAccel);
  return false;
}

void Posture_AccEETask::teardown(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController &>(ctl_);
  ctl.solver().removeTask(ctl.accEETask_RFoot);
  ctl.solver().removeTask(ctl.accEETask_LFoot);
  ctl.utils_.teardown_rl_state(ctl, "Posture_AccEETask");
}

EXPORT_SINGLE_STATE("Posture_AccEETask", Posture_AccEETask)
