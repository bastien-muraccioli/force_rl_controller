#include "PureRL.h"
#include "../ForceRLController.h"

void PureRL::configure(const mc_rtc::Configuration & config)
{
}

void PureRL::start(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.utils_.start_rl_state(ctl, "PureRL");
  ctl.initializeState(false, PURE_RL, true);
  mc_rtc::log::info("PureRL state started");
}

bool PureRL::run(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.utils_.run_rl_state(ctl, "PureRL");
  ctl.tasksComputation(ctl.q_rl);
  return false;
}

void PureRL::teardown(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController &>(ctl_);
  ctl.utils_.teardown_rl_state(ctl, "PureRL");
}

EXPORT_SINGLE_STATE("PureRL", PureRL)
