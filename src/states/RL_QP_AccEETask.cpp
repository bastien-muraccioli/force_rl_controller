#include "RL_QP_AccEETask.h"
#include "../ForceRLController.h"

void RL_QP_AccEETask::configure(const mc_rtc::Configuration & config)
{
}

void RL_QP_AccEETask::start(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.utils_.start_rl_state(ctl, "RL_QP_AccEETask");
  ctl.initializeState(false, FORCE_TASK, true);
  // ctl.wrenchTask_LFoot->targetTorque(ctl.wrenchTorqueTarget);
  // ctl.wrenchTask_RFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.accEETask_RFoot->refAccel(ctl.accEETask_RFoot_target);
  ctl.accEETask_LFoot->refAccel(ctl.accEETask_LFoot_target);
  ctl.FDTask->refAccel(ctl.refJointAccel);
  ctl.FDTask->weight(1.0);
  ctl.solver().addTask(ctl.FDTask);
  ctl.solver().addTask(ctl.accEETask_RFoot);
  ctl.solver().addTask(ctl.accEETask_LFoot);
  mc_rtc::log::info("RL_QP_AccEETask state started");
}

bool RL_QP_AccEETask::run(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.utils_.run_rl_state(ctl, "RL_QP_AccEETask");
  ctl.tasksComputation(ctl.q_rl);
  // ctl.wrenchTask_LFoot->targetTorque(ctl.wrenchTorqueTarget);
  // ctl.wrenchTask_RFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.accEETask_RFoot->refAccel(ctl.accEETask_RFoot_target);
  ctl.accEETask_LFoot->refAccel(ctl.accEETask_LFoot_target);
  ctl.FDTask->refAccel(ctl.refJointAccel);
  return false;
}

void RL_QP_AccEETask::teardown(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController &>(ctl_);
  ctl.solver().removeTask(ctl.accEETask_RFoot);
  ctl.solver().removeTask(ctl.accEETask_LFoot);
  ctl.utils_.teardown_rl_state(ctl, "RL_QP_AccEETask");
}

EXPORT_SINGLE_STATE("RL_QP_AccEETask", RL_QP_AccEETask)
