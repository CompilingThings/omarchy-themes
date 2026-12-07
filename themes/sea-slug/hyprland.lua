local active_border_color = { colors = { "rgba(f5821fff)", "rgba(5ba8f0ff)" }, angle = 45 }
local inactive_border_color = "rgba(161c22cc)"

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

-- A faint orange glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(f5821f33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
