#include "Posture_ForceTask.h"
#include <mc_rtc/logging.h>
#include "../ForceRLController.h"

void Posture_ForceTask::configure(const mc_rtc::Configuration & config)
{
}

void Posture_ForceTask::start(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.initializeState(false, FORCE_TASK, false);
  ctl.wrenchTask_LFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.wrenchTask_RFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.FDTask->refAccel(ctl.refJointAccel);
  ctl.FDTask->weight(1.0);
  ctl.solver().addTask(ctl.FDTask);
  ctl.solver().addTask(ctl.wrenchTask_LFoot);
  ctl.solver().addTask(ctl.wrenchTask_RFoot);
  mc_rtc::log::info("Posture_ForceTask state started");
}

bool Posture_ForceTask::run(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.tasksComputation(ctl.q_zero_vector);
  ctl.wrenchTask_LFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.wrenchTask_RFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.FDTask->refAccel(ctl.refJointAccel);
  return false;
}

void Posture_ForceTask::teardown(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.solver().removeTask(ctl.wrenchTask_LFoot);
  ctl.solver().removeTask(ctl.wrenchTask_RFoot);
}

EXPORT_SINGLE_STATE("Posture_ForceTask", Posture_ForceTask)
