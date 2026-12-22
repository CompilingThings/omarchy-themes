local active_border_color = { colors = { "rgba(8bcbb1ff)", "rgba(d88d91ff)" }, angle = 45 }
local inactive_border_color = "rgba(203b31cc)"

hl.config({
  general = {
    col = {
      active_border = active_border_color,
      inactive_border = inactive_border_color,
    },
  },

  group = {
    col = {
      border_active = active_border_color,
      border_inactive = inactive_border_color,
    },
  },
})

-- A faint jade glow round the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(8bcbb133)",
      color_inactive = "rgba(00000000)",
    },
  },
})
