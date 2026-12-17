local active_border_color = { colors = { "rgba(faa968ff)", "rgba(8cbfb8ff)" }, angle = 45 }
local inactive_border_color = "rgba(0a2540cc)"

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

-- A faint apricot glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(faa96833)",
      color_inactive = "rgba(00000000)",
    },
  },
})
