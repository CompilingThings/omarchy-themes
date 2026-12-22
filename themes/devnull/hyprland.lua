local active_border_color = { colors = { "rgba(ff9f0aff)", "rgba(a6dcefff)" }, angle = 45 }
local inactive_border_color = "rgba(2c2c2ecc)"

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

-- A rim of orange light around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(ff9f0a33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
